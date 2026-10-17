#ifndef COMMAND_CODA_QUERY_HPP
#define COMMAND_CODA_QUERY_HPP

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

#include <osmium/fwd.hpp>
#include <osmium/index/id_set.hpp>
#include <osmium/index/nwr_array.hpp>
#include <osmium/index/relations_map.hpp>
#include <osmium/osm/entity_bits.hpp>
#include <osmium/osm/item_type.hpp>
#include <osmium/osm/types.hpp>

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

class CommandCodaQuery : public CommandWithCoda, public with_osm_output {

    osmium::nwr_array<osmium::index::IdSetDense<osmium::unsigned_object_id_type>> m_matching_ids;
    osmium::nwr_array<osmium::index::IdSetDense<osmium::unsigned_object_id_type>> m_ids;

    osmium::item_type m_default_item_type = osmium::item_type::node;

    bool m_add_referenced_objects = false;
    bool m_remove_tags = false;
    bool m_verbose_ids = false;

    osmium::osm_entity_bits::type get_needed_types() const;
    std::size_t count_ids() const noexcept;

    void find_referenced_objects(osmium::coda::Database &db);

    void mark_rel_ids(const osmium::index::RelationsMapIndex& rel_in_rel, osmium::unsigned_object_id_type parent_id);
    void find_relations_in_relations(osmium::coda::Database &db);
    void find_nodes_and_ways_in_relations(osmium::coda::Database &db);
    void find_nodes_in_ways(osmium::coda::Database &db);

public:

    explicit CommandCodaQuery(const CommandFactory& command_factory) :
        CommandWithCoda(command_factory) {
    }

    bool setup(const std::vector<std::string>& arguments) final;

    void show_arguments() final;

    bool run() final;

    const char* name() const noexcept final {
        return "coda-query";
    }

    const char* synopsis() const noexcept final {
        return "osmium coda-query [OPTIONS] CODA-DATABASE ID...\n"
               "       osmium coda-query [OPTIONS] CODA-DATABASE -i ID-FILE\n"
               "       osmium coda-query [OPTIONS] CODA-DATABASE -I ID-OSM-FILE";
    }

}; // class CommandCodaQuery


#endif // COMMAND_CODA_QUERY_HPP
