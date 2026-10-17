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

#include "command_coda_create.hpp"

#include "util.hpp"

#include "exception.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/io/any_input.hpp>

#include <boost/program_options.hpp>

#include <string>
#include <vector>

bool CommandCodaCreate::setup(const std::vector<std::string>& arguments) {
    po::options_description opts_cmd{"COMMAND OPTIONS"};
    opts_cmd.add_options()
    ("with-indexes,i", "Create object to parent indexes")
    ;

    const po::options_description opts_common{add_common_options(false)};
    const po::options_description opts_input{add_single_input_options()};

    po::options_description hidden;
    hidden.add_options()
    ("database-directory", po::value<std::string>(), "Database")
    ("input-filename", po::value<std::string>(), "Input file")
    ;

    po::options_description desc;
    desc.add(opts_cmd).add(opts_common).add(opts_input);

    po::options_description parsed_options;
    parsed_options.add(desc).add(hidden);

    po::positional_options_description positional;
    positional.add("database-directory", 1);
    positional.add("input-filename", 1);

    po::variables_map vm;
    po::store(po::command_line_parser(arguments).options(parsed_options).positional(positional).run(), vm);
    po::notify(vm);

    if (!setup_common(vm, desc)) {
        return false;
    }
    setup_database_directory(vm);
    setup_input_file(vm);

    if (m_input_file.has_multiple_object_versions()) {
        throw argument_error{"Input file must be an OSM data file."};
    }

    if (vm.count("with-indexes")) {
        m_with_indexes = true;
    }

    return true;
}

void CommandCodaCreate::show_arguments() {
    show_single_input_arguments(m_vout);
    show_coda_arguments(m_vout);
    m_vout << "    with_indexes: " << yes_no(m_with_indexes);
}

bool CommandCodaCreate::run() {
    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::create;
    config.with_indexes = m_with_indexes;

    m_vout << "Creating database '" << database_directory() << "'\n";
    osmium::coda::Database db{database_directory(), config};

    m_vout << "Reading input file '" << m_input_file.filename() << "'\n";
    osmium::io::Reader reader{input_file()};

    db.open();

    while (const osmium::memory::Buffer buffer = reader.read()) {
        for (const auto& object : buffer.select<osmium::OSMObject>()) {
            db.add_object(object);
        }
    }

    db.close();

    reader.close();

    show_memory_used();
    m_vout << "Done.\n";

    return true;
}

