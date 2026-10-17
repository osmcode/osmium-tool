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

#include "command_coda_info.hpp"

#include "exception.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/io/any_input.hpp>

#include <boost/program_options.hpp>

#include <string>
#include <vector>

bool CommandCodaInfo::setup(const std::vector<std::string>& arguments) {
    const po::options_description opts_common{add_common_options(false)};

    po::options_description hidden;
    hidden.add_options()
    ("database-directory", po::value<std::string>(), "Database")
    ;

    po::options_description desc;
    desc.add(opts_common);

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
    setup_database_directory(vm);

    return true;
}

void CommandCodaInfo::show_arguments() {
    show_coda_arguments(m_vout);
}

bool CommandCodaInfo::run() {
    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::read_only;

    m_vout << "Opening database '" << database_directory() << "'\n";
    osmium::coda::Database db{database_directory(), config};
    db.open();

    for (const auto&[k, v] : db.get_properties()) {
        std::cout << k << '=' << v << '\n';
    }

    db.close();

    m_vout << "Done.\n";

    return true;
}

