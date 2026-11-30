module app.game;
import app.config;
import app.game.camera;
import app.game.aabb;
import core.console;
import core.transform;
import core.random;
import app.game.entity.particle.bubble;
import app.game.entity.particle.drop;
import app.game.entity.particle.sense;
import app.game.entity.water_line;
import core.sound;
import app.game.particle_spawn;
import app.game.save;

std::mutex quad_tree_insert_mutex;

namespace sheet {
    void Game::update_unlocked(cF32 dt) {
        for (auto& i : m_unlocked_entities) {
            if (i) i->update(dt);
        }
        particle::check_to_erase({ 0.0F, 0.0F, m_farthest_level_tile.x, m_farthest_level_tile.y });
        particle::check_to_spawn();

        if (m_time_left_unlocked > 0) {
            //console::log(class_name(), "::update_unlocked() m_time_left_unlocked: ", (int)m_time_left_unlocked, "\n");
            --m_time_left_unlocked;
            if (m_time_left_unlocked == 0) {
                for (auto it = m_unlocked_entities.begin(); it != m_unlocked_entities.end();) {
                    if (!*it) continue;
                    if ((*it)->type() == entity::Type::spawner_drop_rain) {
                        //console::log("Game::update_unlocked() erase spawn drop rain ", m_unlocked_entities.size(), "\n");
                        it = m_unlocked_entities.erase(it);
                    }
                    else {
                        ++it;
                    }
                }
            }
        }

    }
    void Game::update(cF32 dt) {
        camera::update(view());

        //if (m_time_left_unlocked > 0) {            
        //    particle::update(dt);
        //    std::for_each(m_water_entities.begin(), m_water_entities.end(),
        //        [dt](auto& e) {
        //            if (e) e->update(0.0F);
        //        }
        //    );
        //
        //    m_quad_tree.clear();
        //    for (I32 aabb = 0; aabb < aabb::size(); ++aabb) {
        //        m_quad_tree.insert(aabb);
        //    }
        //    m_quad_tree.check_collisions();
        //    return;
        //}

        if (is_pressed(input::Key::esc)) {
            release(input::Key::esc);
            console::log("sheet::Game::update() pressed esc\n");
            sheet::game::clear_current_save_data();
            transition(sheet::Type::game, sheet::Type::menu_start);
            return;
        }
        if (is_pressed(input::Key::f1) or is_pressed(input::Key::equal)) {
            release(input::Key::f1);
            release(input::Key::equal);
            //console::log("level path: ", m_level_path, "\n");
            //m_next_start = start::Type::none;

            m_start_info = { .type = start::Type::none,
                             .number = 0 };

            transition(Type::game, Type::edit);
            return;
        }

        /*if (is_pressed(input::Key::t)) {
            release(input::Key::t);
            console::log("sheet::Game::update() pressed t\n");

            m_start_info = { .type = start::Type::center,
                             .number = 0 };

            m_type       = sheet::Type::none;
            m_transition_to = sheet::Type::game;

            return;
        }*/

        if (is_pressed(input::Key::l)) {
            release(input::Key::l);
            entity::clear_parsed_configs();
        }

        if (!s_is_console_down) {
            if (is_pressed(input::Key::p)) {
                release(input::Key::p);
                camera::init_shake(32, 2, { 24, 32 }, { 64, 64 }, 0.01F);
            }
            if (m_time_left_moving_camera > 0) --m_time_left_moving_camera;
            if (is_pressed(input::Key::ctrl)) {
                if (m_time_left_moving_camera > 0 and m_time_left_moving_camera < 9) {
                    //camera::focal_point = { view().w / 2.0F, view().h / 2.0F }; // quick tap, reset
                    camera::focus_offset = {};
                    m_player.radians(m_player.sprite_is_leftward() ? std::numbers::pi : 0.0F);
                }
                m_time_left_moving_camera = 10;
                if (is_pressed(input::Key::left))  camera::focus_offset.x -= 4.0F;
                if (is_pressed(input::Key::right)) camera::focus_offset.x += 4.0F;
                if (is_pressed(input::Key::up))    camera::focus_offset.y -= 4.0F;
                if (is_pressed(input::Key::down))  camera::focus_offset.y += 4.0F;
            }

            if (is_pressed(input::Key::g)) {
                release(input::Key::g);
                m_is_to_draw_aabb = !m_is_to_draw_aabb;
            }
            if (is_pressed(input::Key::q)) {
                release(input::Key::q);
                m_quad_tree.is_hidden(!m_quad_tree.is_hidden());
            }            
            /*if (is_pressed(input::Key::enter)) {
                release(input::Key::enter);
                if (m_camera.focus_transform == m_player.get_transform()) {
                    m_camera.focus_transform = m_player2.get_transform();
                } else if (m_camera.focus_transform == m_player2.get_transform()) {
                    m_camera.focus_transform = m_player3.get_transform();
                } else if (m_camera.focus_transform == m_player3.get_transform()) {
                    m_camera.focus_transform = m_player.get_transform();
                }
            }*/

            //console::log("sheet::Game::update mouse: ", input::mouse.x, " ", input::mouse.y, "\n");

            /*if (is_pressed(input::Key::up)) {
                release(input::Key::up);
                console::log("Game::update pressed up\n");
            }*/

            if (is_pressed(input::Key::v)) {
                release(input::Key::v);
                m_is_to_change_view = true;
                if (view() == RectU{ 0, 0, 480, 270 }) {
                    view(RectU{ 0, 0, app::config::extent().x, app::config::extent().y });
                } else {
                    view(RectU{ 0, 0, 480, 270 });
                }
            }
        }

        //console::log("sheet::Game::update() window size: ", app::config::extent().x, " ", app::config::extent().y, "\n");

        //console::log("level transform: ", m_level_transform, " position: ", transform::get(m_level_transform)->position.x, "\n");
        //console::log("transforms: ", transform::size(), " unused: ", transform::unused_size(), "\n");


        //console::log("sheet::Game::update() view: ", view().w, " ", view().h, "\n");

        
        m_bg_planes.velocity(-camera::velocity() / 2.0F);

        
        if (m_time_left_unlocked > 0) {
            m_player.anim_source_x(0);
            if (m_player.is_pressed(m_player.key_left)) {
                console::log(class_name(), "::update() player press left\n");
                m_player.release(m_player.key_left);
            }
            if (m_player.is_pressed(m_player.key_right)) {
                console::log(class_name(), "::update() player press right\n");
                m_player.release(m_player.key_right);
            }
        } else {
            m_player.update(dt);
        }
        

        m_bg_planes.update(dt);
        //console::log("focus transform: ", camera::focus_transform, " ", m_player.get_transform(), "\n");
        U8 time_left_unlocked = m_time_left_unlocked;
        std::for_each(/*std::execution::par_unseq, */m_entities.begin(), m_entities.end(),
            [time_left_unlocked, dt](auto& e) {
                if (e and e->type() != entity::Type::bridge and !entity::is_water_line(e->type()) and !entity::is_track(e->type())
                    ) {
                    if (time_left_unlocked > 0) {
                        if (entity::is_train(e->type())) {
                            e->time_left_alive(0);
                        }
                        if (!entity::is_trigger(e->type())) {
                            e->anim_source_x(0);
                        }
                        e->velocity({});
                    }                    
                    e->update(dt);
                }
            }
        );

        std::for_each(m_bridge_entities.begin(), m_bridge_entities.end(),
            [dt](auto& we) {
                if (we) {              
                    we->update(dt);
                }
            }
        );

        std::for_each(m_water_entities.begin(), m_water_entities.end(),
            [time_left_unlocked, dt](auto& we) {
                if (we) {
                    //if (time_left_unlocked > 0) {
                    //    we->velocity_y(0.0F);
                    //}
                    we->update(dt);
                }
            }
        );


        if (camera::focus_transform == m_player.transform() and
            (m_player.position().x < -8.0F or m_player.position().x > m_window_w - 8.0F)) {
            m_start_info = m_player.next_start();
            
            //m_type       = sheet::Type::none;
            //m_transition_from = sheet::Type::game;
            //m_transition_to   = sheet::Type::game;
            //m_is_to_transition = true;
            transition(sheet::Type::game, sheet::Type::game);

            m_next_level = m_player.next_level();
            console::log("sheet::Game next level: ", start::to_string(m_next_level), "\n");
            return;
            //restart();
        }

        //next_start(m_player.next_start().type);

        
        if (m_player.is_to_save()) {
            m_is_to_save_game = true;
            m_player.is_to_save(false);
        }

        
        //m_player2.update(dt);
        //m_player3.update(dt);

        
       /* for (auto& i : m_entities) {
            if (i and i->time_left_alive() > 0) i->time_left_alive(i->time_left_alive() - 1);
        }*/


        
        /*else if (m_camera.focus_transform == m_player2.get_transform() and
            (m_player2.position().x < -8.0F or m_player2.position().x > m_window_w)) {
            start_info(m_player2.next_start());
            restart();
        } else if (m_camera.focus_transform == m_player3.get_transform() and
            (m_player3.position().x < -8.0F or m_player3.position().x > m_window_w)) {
            start_info(m_player3.next_start());
            restart();
        }*/



        //app::config::view(view());
        particle::update(dt);

        //check_collision();
        //collision_grid::update();

        //collision::check(-camera::position);



        //console::log("player aabb 0: ", m_player.aabb_id(0), "\n");


        
        //collision_grid::update();


        //console::log("cell id:", collision_grid::id_at(aabb::UL(m_player.aabb(aabb::Name::body))), "\n");

        //collision_grid::check_collision();

        //for (size_t i = 0; i < aabb::size(); ++i) {
            
        //}
        
        transform::position(m_mouse_transform, input::mouse);
        //console::log("position: ", transform::position(m_mouse_transform).x + camera::position.x, " ",
          //                         transform::position(m_mouse_transform).y + camera::position.y, "\n");
        
        //console::log(m_quad_tree.id_of(test_aabb), "\n");


        m_quad_tree.clear();
        for (I32 aabb = 0; aabb < aabb::size(); ++aabb) {
            m_quad_tree.insert(aabb);
        }
        m_quad_tree.check_collisions(dt);
    }
}