#ifndef COMMAND_CODA_UPDATE_HPP
#define COMMAND_CODA_UPDATE_HPP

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

#include <string>
#include <vector>

class CommandCodaUpdate : public CommandWithCoda, public with_single_osm_input {

public:

    explicit CommandCodaUpdate(const CommandFactory& command_factory) :
        CommandWithCoda(command_factory) {
    }

    bool setup(const std::vector<std::string>& arguments) final;

    void show_arguments() final;

    bool run() final;

    const char* name() const noexcept final {
        return "coda-update";
    }

    const char* synopsis() const noexcept final {
        return "osmium coda-update [OPTIONS] CODA-DATABASE OSM-CHANGE-FILE";
    }

}; // class CommandCodaUpdate


#endif // COMMAND_CODA_UPDATE_HPP
