export module app.game;
import core.sheet;
import core.bitmap_text;
import app.game.camera;
import core.console;
import app.game.aabb;
import app.game.entity;
import app.game.entity.particle;
import app.game.entity.player;
import core.input;
import core.line;
import app.game.particle_spawn;
import app.game.multiplane;
import core.sprite;
import core.transform;
import core.types;
import std;

import app.game.quad_tree;

export namespace sheet {
    class Game : public Object {
    private:
        U16 m_window_w = 0,
            m_window_h = 0;

        I32 m_level_transform = -1;

        U32 m_timer = 0;
        entity::Player m_player;
        //entity::Player m_player2;
        //entity::Player m_player3;

        Vec2F m_start_position = { 0.0F, 0.0F };
        //entity::Type m_level_start = entity::Type::level_start;

        std::vector<I32> m_level_sprites;

        Vec2F m_farthest_level_tile{};

        std::vector<entity::Object*> m_entities,
                                     m_bridge_entities,
                                     m_trigger_entities,
                                     m_water_entities;

        std::list<entity::Object*> m_unlocked_entities;

        //std::vector<std::pair<Vec2I, QuadTree*>> m_level_quad_trees;

        std::vector<Vec2I> m_grid_coords;

        std::filesystem::path m_level_path = "res/level/test.bin";
        
        Multiplane m_bg_planes;

        U8 m_time_left_moving_camera = 0;

        I32 test_aabb = -1;
        I32 m_mouse_transform = -1;

        QuadTree m_quad_tree;


        std::map<U16, std::string> load_types_from_bin();
        void load_level(const std::filesystem::path& path);

        bool create_trail_from(entity::Object* trigger_entity);

        void connect_bridges(cVec2F offset_to_next);
        void connect_water();
    public:
        const char* class_name() override { return "sheet::Game"; }
        Game() = delete;
        Game(cU16 window_w, cU16 window_h, const std::filesystem::path level_path, start::Info start_info);
        ~Game() {
            clear();
        }        
        void clear() {
            console::log("sheet::Game::clear()\n");

            //entity::clear_parsed_configs();

            camera::remove_transform(m_level_transform);
            camera::remove_transform(m_player.transform());
            //camera::difference = 0.0F;
            camera::clear();

            m_visible_layers.clear();
            //console::log("sheet::Game::clear() quad trees\n");
            //for (auto& i : m_level_quad_trees) {
            //    if (i.second) delete i.second;
            //}
            //m_level_quad_trees.clear();
            
            //console::log("sheet::Game::clear() entities\n");
            for (auto& i : m_entities) {
                if (i) delete i;
            }
            m_entities.clear();
            //console::log("sheet::Game::clear() water entities\n");
            m_water_entities.clear();
            //console::log("sheet::Game::clear() unlocked entities\n");
            m_unlocked_entities.clear();
            //console::log("sheet::Game::clear() trigger entities\n");
            m_trigger_entities.clear();

            //console::log("sheet::Game::clear() level sprites\n");
            for (auto& i : m_level_sprites) {
                //std::cout << "sheet::Game::clear() level sprite: " << i << "\n";
                sprite::erase(i);
            }
            m_level_sprites.clear();

            //console::log("sheet::Game::clear() aabb\n");
            aabb::clear();
            //console::log("sheet::Game::clear() particle\n");
            particle::clear();

            transform::erase(m_level_transform);
            input::erase(m_input);

            //collision_grid::reset();
        }
        

        void update(cF32 dt) override;
        void update_unlocked(cF32 dt) override;

        std::filesystem::path level_path_to_save() override {
            return m_level_path;
        }
    };
}