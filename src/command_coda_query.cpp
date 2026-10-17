/*

Osmium -- OpenStreetMap data manipulation command line tool
https://osmcode.org/osmium-tool/

Copyright (C) 2013-2026  Jochen Topf <jochen@topf.org>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

*/

#include "command_coda_query.hpp"

#include "exception.hpp"
#include "id_file.hpp"
#include "util.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/index/relations_map.hpp>
#include <osmium/io/header.hpp>
#include <osmium/io/reader.hpp>
#include <osmium/io/writer.hpp>
#include <osmium/memory/buffer.hpp>
#include <osmium/osm.hpp>
#include <osmium/osm/types_from_string.hpp>
#include <osmium/util/progress_bar.hpp>
#include <osmium/util/string.hpp>
#include <osmium/util/verbose_output.hpp>

#include <boost/program_options.hpp>

#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::size_t CommandCodaQuery::count_ids() const noexcept {
    return m_ids(osmium::item_type::node).size() +
           m_ids(osmium::item_type::way).size() +
           m_ids(osmium::item_type::relation).size();
}

bool CommandCodaQuery::setup(const std::vector<std::string>& arguments) {
    po::options_description opts_cmd{"COMMAND OPTIONS"};
    opts_cmd.add_options()
    ("default-type", po::value<std::string>()->default_value("node"), "Default item type")
    ("id-file,i", po::value<std::vector<std::string>>(), "Read OSM IDs from text file")
    ("id-osm-file,I", po::value<std::vector<std::string>>(), "Read OSM IDs from OSM file")
    ("add-referenced,r", "Recursively add referenced objects")
    ("remove-tags,t", "Remove tags from objects not explicitly requested")
    ("verbose-ids", "Print all requested and missing IDs")
    ;

    const po::options_description opts_common{add_common_options()};
    const po::options_description opts_output{add_output_options()};

    po::options_description hidden;
    hidden.add_options()
    ("database-directory", po::value<std::string>(), "Database")
    ("ids", po::value<std::vector<std::string>>(), "OSM IDs")
    ;

    po::options_description desc;
    desc.add(opts_cmd).add(opts_common).add(opts_output);

    po::options_description parsed_options;
    parsed_options.add(desc).add(hidden);

    po::positional_options_description positional;
    positional.add("database-directory", 1);
    positional.add("ids", -1);

    po::variables_map vm;
    po::store(po::command_line_parser(arguments).options(parsed_options).positional(positional).run(), vm);
    po::notify(vm);

    if (!setup_common(vm, desc)) {
        return false;
    }
    setup_database_directory(vm);
    setup_output_file(vm);

    if (vm.count("add-referenced")) {
        m_add_referenced_objects = true;
    }

    if (vm.count("default-type")) {
        m_default_item_type = parse_item_type(vm["default-type"].as<std::string>());
    }

    if (vm.count("remove-tags")) {
        m_remove_tags = true;
        if (!m_add_referenced_objects) {
            std::cerr << "Warning! Without -r/--add-referenced use of -t/--remove-tags isn't doing anything.\n";
        }
    }

    if (vm.count("verbose-ids")) {
        m_vout.verbose(true);
        m_verbose_ids = true;
    }

    if (vm.count("id-file")) {
        for (const std::string& filename : vm["id-file"].as<std::vector<std::string>>()) {
            if (filename == "-") {
                m_vout << "Reading IDs from STDIN...\n";
                read_id_file(std::cin, m_ids, m_default_item_type);
            } else {
                std::ifstream id_file{filename};
                if (!id_file.is_open()) {
                    throw argument_error{"Could not open file '" + filename + "'"};
                }
                m_vout << "Reading ID file...\n";
                read_id_file(id_file, m_ids, m_default_item_type);
            }
        }
    }

    if (vm.count("id-osm-file")) {
        for (const std::string& filename : vm["id-osm-file"].as<std::vector<std::string>>()) {
            m_vout << "Reading OSM ID file...\n";
            read_id_osm_file(filename, m_ids);
        }
    }

    if (vm.count("ids")) {
        std::string sids;
        for (const auto& s : vm["ids"].as<std::vector<std::string>>()) {
            sids += s + " ";
        }
        for (const auto& s : osmium::split_string(sids, "\t ;,/|", true)) {
            parse_and_add_id(s, m_ids, m_default_item_type);
        }
    }

    if (no_ids(m_ids)) {
        throw argument_error{"Please specify IDs to look for on command line or with option --id-file/-i or --id-osm-file/-I."};
    }

    m_matching_ids = m_ids;

    return true;
}

void CommandCodaQuery::show_arguments() {
    show_coda_arguments(m_vout);
    show_output_arguments(m_vout);

    m_vout << "  other options:\n";
    m_vout << "    add referenced objects: " << yes_no(m_add_referenced_objects);
    if (m_add_referenced_objects) {
        m_vout << "    remove tags on non-matching objects: " << yes_no(m_remove_tags);
    }
    m_vout << "    default object type: " << osmium::item_type_to_name(m_default_item_type) << "\n";
    if (m_verbose_ids) {
        m_vout << "    looking for these ids:\n";
        m_vout << "      nodes:";
        for (const auto id : m_ids(osmium::item_type::node)) {
            m_vout << " " << id;
        }
        m_vout << "\n";
        m_vout << "      ways:";
        for (const auto id : m_ids(osmium::item_type::way)) {
            m_vout << " " << id;
        }
        m_vout << "\n";
        m_vout << "      relations:";
        for (const auto id : m_ids(osmium::item_type::relation)) {
            m_vout << " " << id;
        }
        m_vout << "\n";
    } else {
        m_vout << "    looking for " << m_ids(osmium::item_type::node).size() << " node ID(s), "
                                     << m_ids(osmium::item_type::way).size() << " way ID(s), and "
                                     << m_ids(osmium::item_type::relation).size() << " relation ID(s)\n";
    }
}

osmium::osm_entity_bits::type CommandCodaQuery::get_needed_types() const {
    osmium::osm_entity_bits::type types = osmium::osm_entity_bits::nothing;

    if (!m_ids(osmium::item_type::node).empty()) {
        types |= osmium::osm_entity_bits::node;
    }
    if (!m_ids(osmium::item_type::way).empty()) {
        types |= osmium::osm_entity_bits::way;
    }
    if (!m_ids(osmium::item_type::relation).empty()) {
        types |= osmium::osm_entity_bits::relation;
    }

    return types;
}

namespace {

void print_missing_ids(const char* type, const osmium::index::IdSetDense<osmium::unsigned_object_id_type>& set) {
    if (set.empty()) {
        return;
    }
    std::cerr << "Missing " << type << " IDs:";
    for (const auto id : set) {
        std::cerr << ' ' << id;
    }
    std::cerr << '\n';
}

} // anonymous namespace

void CommandCodaQuery::mark_rel_ids(const osmium::index::RelationsMapIndex& rel_in_rel, osmium::unsigned_object_id_type parent_id) {
    rel_in_rel.for_each(parent_id, [&](osmium::unsigned_object_id_type member_id) {
        if (m_ids(osmium::item_type::relation).check_and_set(member_id)) {
            mark_rel_ids(rel_in_rel, member_id);
        }
    });
}

void CommandCodaQuery::find_relations_in_relations(osmium::coda::Database &db) {
    m_vout << "  Find relations in relations...\n";

    osmium::memory::Buffer buffer{1024};
    for (const auto id : m_ids.relations()) {
        if (db.get_relation(buffer, id)) {
            auto const &relation = buffer.get<osmium::Relation>(0);
            for (const auto& member : relation.members()) {
                if (member.type() == osmium::item_type::relation) {
                    m_ids.relations().set(member.positive_ref());
                }
            }
            buffer.clear();
        }
    }
}

void CommandCodaQuery::find_nodes_and_ways_in_relations(osmium::coda::Database &db) {
    m_vout << "  Find nodes/ways in relations...\n";

    osmium::memory::Buffer buffer{1024};
    for (const auto id : m_ids.relations()) {
        if (db.get_relation(buffer, id)) {
            auto const &relation = buffer.get<osmium::Relation>(0);
            for (const auto& member : relation.members()) {
                if (member.type() == osmium::item_type::node) {
                    m_ids.nodes().set(member.positive_ref());
                } else if (member.type() == osmium::item_type::way) {
                    m_ids.ways().set(member.positive_ref());
                }
            }
            buffer.clear();
        }
    }
}

void CommandCodaQuery::find_nodes_in_ways(osmium::coda::Database &db) {
    m_vout << "  Find nodes in ways...\n";

    osmium::memory::Buffer buffer{1024};
    for (const auto id : m_ids.ways()) {
        if (db.get_way(buffer, id)) {
            add_nodes(buffer.get<osmium::Way>(0), m_ids);
            buffer.clear();
        }
    }
}

void CommandCodaQuery::find_referenced_objects(osmium::coda::Database &db) {
    m_vout << "Following references...\n";

    if (!m_ids.relations().empty()) {
        // Resolve one level of relations in relations
        find_relations_in_relations(db);
        find_nodes_and_ways_in_relations(db);
    }

    if (!m_ids(osmium::item_type::way).empty()) {
        find_nodes_in_ways(db);
    }

    m_vout << "Done following references.\n";
}

bool CommandCodaQuery::run() {
    m_vout << "Opening output file...\n";
    osmium::io::Writer writer{m_output_file, m_output_overwrite, m_fsync};

    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::read_only;

    m_vout << "Opening database '" << database_directory() << "'\n";
    osmium::coda::Database db{database_directory(), config};
    db.open();

    osmium::io::Header header;
    setup_header(header);
    writer.set_header(header);

    if (m_add_referenced_objects) {
        find_referenced_objects(db);
    }

    osmium::memory::Buffer buffer{1024};
    for (const auto id : m_ids.nodes()) {
        auto* node = db.get_node(buffer, id);
        if (node) {
            if (m_remove_tags && !m_matching_ids.nodes().get(id)) {
                node->remove_tags();
            }
            writer(*node);
            buffer.clear();
            m_ids.nodes().unset(id);
        }
    }
    for (const auto id : m_ids.ways()) {
        auto* way = db.get_way(buffer, id);
        if (way) {
            if (m_remove_tags && !m_matching_ids.ways().get(id)) {
                way->remove_tags();
            }
            writer(*way);
            buffer.clear();
            m_ids.ways().unset(id);
        }
    }
    for (const auto id : m_ids.relations()) {
        auto *relation = db.get_relation(buffer, id);
        if (relation) {
            if (m_remove_tags && !m_matching_ids.relations().get(id)) {
                relation->remove_tags();
            }
            writer(*relation);
            buffer.clear();
            m_ids.relations().unset(id);
        }
    }

    db.close();

    m_vout << "Closing output file...\n";
    writer.close();

    if (no_ids(m_ids)) {
        m_vout << "Found all objects.\n";
    } else {
        m_vout << "Did not find " << count_ids() << " object(s).\n";
        if (m_verbose_ids) {
            print_missing_ids("node",     m_ids(osmium::item_type::node));
            print_missing_ids("way",      m_ids(osmium::item_type::way));
            print_missing_ids("relation", m_ids(osmium::item_type::relation));
        }
    }

    show_memory_used();

    m_vout << "Done.\n";

    return no_ids(m_ids);
}

