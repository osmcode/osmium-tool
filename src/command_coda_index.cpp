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

#include "command_coda_index.hpp"

#include "exception.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/util/verbose_output.hpp>

#include <boost/program_options.hpp>

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

bool CommandCodaIndex::setup(const std::vector<std::string>& arguments) {
    po::options_description opts_cmd{"COMMAND OPTIONS"};
    opts_cmd.add_options()
    ("dump,d", "Dump index")
    ;

    const po::options_description opts_common{add_common_options()};

    po::options_description hidden;
    hidden.add_options()
    ("database-directory", po::value<std::string>(), "Database")
    ("index", po::value<std::string>(&m_index), "Index (one of 'locations', 'n2w', 'n2r', 'w2r', or 'r2r')")
    ("id", po::value<osmium::unsigned_object_id_type>(&m_id), "OSM ID")
    ;

    po::options_description desc;
    desc.add(opts_cmd).add(opts_common);

    po::options_description parsed_options;
    parsed_options.add(desc).add(hidden);

    po::positional_options_description positional;
    positional.add("database-directory", 1);
    positional.add("index", 1);
    positional.add("id", -1);

    po::variables_map vm;
    po::store(po::command_line_parser(arguments).options(parsed_options).positional(positional).run(), vm);
    po::notify(vm);

    if (!setup_common(vm, desc)) {
        return false;
    }
    setup_database_directory(vm);

    if (m_index != "locations" && m_index != "n2w" && m_index != "n2r" && m_index != "w2r" && m_index != "r2r") {
        throw argument_error{"Unknown index '" + m_index + "', available are 'locations', 'n2w', 'n2r', 'w2r', and 'r2r'."};
    }

    if (vm.count("dump")) {
        m_dump = true;
    }

    if (vm.count("id") && m_dump) {
        throw argument_error{"Can only either dump the index or query it"};
    }

    return true;
}

void CommandCodaIndex::show_arguments() {
    show_coda_arguments(m_vout);

    m_vout << "  other options:\n";
    m_vout << "    index: " << m_index << "\n";

    if (m_dump) {
        m_vout << "    dump: yes\n";
    } else {
        m_vout << "    dump: no\n";
        m_vout << "    id: " << m_id << "\n";
    }
}

namespace {

    void print_ids(osmium::coda::IdToParentsStore& store, osmium::unsigned_object_id_type id) {
        const auto ids = store.get(id);
        for (const auto ref : ids) {
            std::cout << ref << "\n";
        }
    }

} // anonymous namespace

bool CommandCodaIndex::run() {
    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::read_only;

    m_vout << "Opening database '" << database_directory() << "'\n";
    osmium::coda::Database db{database_directory(), config};
    db.open();

    if (m_index == "locations") {
        if (!db.has_locations()) {
            throw std::runtime_error{"Database doesn't contain locations"};
        }

        if (m_dump) {
            db.location_store().dump(1);
        } else {
            const auto location = db.location_store().get(m_id);
            if (location.is_defined()) {
                std::string out;
                location.as_string(std::back_inserter(out));
                out += '\n';
                std::cout << out;
            }
        }
    } else {
        if (!db.has_indexes()) {
            throw std::runtime_error{"Database doesn't contain indexes"};
        }

        auto& store = db.index_store(m_index);

        if (m_dump) {
            store.dump(1);
        } else {
            print_ids(store, m_id);
        }
    }

    db.close();

    show_memory_used();

    m_vout << "Done.\n";

    return true;
}

