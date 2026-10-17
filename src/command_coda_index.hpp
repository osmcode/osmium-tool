#ifndef COMMAND_CODA_INDEX_HPP
#define COMMAND_CODA_INDEX_HPP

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

#include "cmd.hpp" // IWYU pragma: export

#include <osmium/coda/database.hpp>
#include <osmium/osm/types.hpp>

#include <cstddef>
#include <string>
#include <vector>

class CommandCodaIndex : public CommandWithCoda {

    std::string m_index;
    osmium::unsigned_object_id_type m_id = 0;
    bool m_dump = false;

public:

    explicit CommandCodaIndex(const CommandFactory& command_factory) :
        CommandWithCoda(command_factory) {
    }

    bool setup(const std::vector<std::string>& arguments) final;

    void show_arguments() final;

    bool run() final;

    const char* name() const noexcept final {
        return "coda-index";
    }

    const char* synopsis() const noexcept final {
        return "osmium coda-index [OPTIONS] CODA-DATABASE INDEX ID\n";
    }

}; // class CommandCodaIndex


#endif // COMMAND_CODA_INDEX_HPP
