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

#include "command_coda_dump.hpp"

#include "util.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/io/any_output.hpp>

#include <boost/program_options.hpp>

#include <string>
#include <vector>

bool CommandCodaDump::setup(const std::vector<std::string>& arguments) {
    po::options_description opts_cmd{"COMMAND OPTIONS"};
    opts_cmd.add_options()
    ("object-type,t", po::value<std::vector<std::string>>(), "Read only objects of given type (node, way, relation)")
    ;

    const po::options_description opts_common{add_common_options(false)};
    const po::options_description opts_output{add_output_options()};

    po::options_description hidden;
    hidden.add_options()
    ("database-directory", po::value<std::string>(), "Database")
    ;

    po::options_description desc;
    desc.add(opts_cmd).add(opts_common).add(opts_output);

    po::options_description parsed_options;
    parsed_options.add(desc).add(hidden);

    po::positional_options_description positional;
    positional.add("database-directory", 1);

    po::variables_map vm;
    po::store(po::command_line_parser(arguments).options(parsed_options).positional(positional).run(), vm);
    po::notify(vm);

    if (!setup_common(vm, desc)) {
        return false;
    }
    setup_object_type_nwr(vm);
    setup_database_directory(vm);
    setup_output_file(vm);

    return true;
}

void CommandCodaDump::show_arguments() {
    show_coda_arguments(m_vout);
    show_output_arguments(m_vout);
    m_vout << "  other options:\n";
    show_object_types(m_vout);
}

bool CommandCodaDump::run() {
    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::read_only;

    m_vout << "Opening database '" << database_directory() << "'\n";
    osmium::coda::Database db{database_directory(), config};

    osmium::io::Header header;
    setup_header(header);
    header.set("sorting", "Type_then_ID");

    db.open();

    m_vout << "Writing to file '" << m_output_file.filename() << "'\n";
    osmium::io::Writer writer{m_output_file, header, m_output_overwrite, m_fsync};

    if (osm_entity_bits() & osmium::osm_entity_bits::node) {
        m_vout << "Dumping all nodes..\n";
        db.dump_all_nodes(writer);
    }
    if (osm_entity_bits() & osmium::osm_entity_bits::way) {
        m_vout << "Dumping all ways..\n";
        db.dump_all_ways(writer);
    }
    if (osm_entity_bits() & osmium::osm_entity_bits::relation) {
        m_vout << "Dumping all relations..\n";
        db.dump_all_relations(writer);
    }

    writer.close();

    db.close();

    show_memory_used();
    m_vout << "Done.\n";

    return true;
}

