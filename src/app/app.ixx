export module app;
import app.game.aabb;
import app.game.anim;
import app.game.level_config;
import app.game.health;
import app.edit;
import app.game;
import app.game.save;
import app.menu;
import app.overlay;
import core.console;
import core.bitmap_text;
import core.input;
import core.line;
import core.music;
import core.sprite;
import core.sheet;
import core.transform;
import core.types;
import core.window;
import std;

cU32 processor_count = std::thread::hardware_concurrency();

static inline std::mutex s_transition_mutex;
static inline bool s_is_running = true;

export namespace app {    
    void shutdown() {
        s_is_running = false;
    }

    class App {
        std::unique_ptr<Window>   m_window;
        sheet::Type               m_sheet_type;

        std::list<sheet::Object*> m_sheet_objects;

        std::set<U8> m_layers_to_draw;

        std::filesystem::path     m_level_path,
                                  m_level_path_to_save;

        U8 m_time_left_player_save =  0,
            m_time_to_player_save  = 50;
    public:
        App() = delete;
        App(cU16 w, cU16 h, cU8 scale, const char* title) {
            m_window = std::make_unique<Window>(w, h, scale, title);

            //console::log("\033[0;31mApp::App() processor count: ", processor_count, "\033[0m\n");
            console::warning("App::App() processor count: ", processor_count, "\n");

        }
        ~App() {
            for (auto& i : m_sheet_objects) {
                if (i) delete i;
            }
            m_sheet_objects.clear();
        }

        void set_level_path_to_save(const std::filesystem::path& p) {
            m_level_path_to_save = p;
        }

        //sheet::Object* get_sheet(sheet::cType type) {
        //    for (auto it = m_sheet_objects.begin(); it != m_sheet_objects.end(); ++it) {
        //        if ((*it) and (*it)->type() == type) {
        //            return (*it);
        //        }
        //    }
        //    return nullptr;
        //}

        void add_sheet(sheet::cType sheet) {
            console::log("App::add_state() sheet: ", sheet::to_string(sheet), "\n");

            switch (sheet) {
                case sheet::Type::edit: {
                    m_sheet_objects.emplace_back(new sheet::Edit(m_window->w(), m_window->h(), m_level_path));
                    break;
                }
                case sheet::Type::game: {
                    if (m_level_path.empty()) {
                        m_level_path = sheet::game::read_save(0);
                        console::log("App::add_sheet() read_save(): ", m_level_path, "\n");
                        if (m_level_path.empty()) {
                            console::log("App::add_sheet() level path empty!\n");
                            m_level_path = "res/level/test.bin";
                        }
                        LevelConfig::load(m_level_path);
                        LevelConfig::stop_music();
                    }
                    m_sheet_objects.emplace_back(new sheet::Game(m_window->w(), m_window->h(), m_level_path, start::Info{}));
                    break;
                }
                case sheet::Type::menu_options: {
                    m_sheet_objects.emplace_back(new sheet::MenuOptions(m_window->w(), m_window->h()));
                    break;
                }
                case sheet::Type::menu_start: {
                    m_sheet_objects.emplace_back(new sheet::MenuStart(m_window->w(), m_window->h()));
                    break;
                }
                case sheet::Type::overlay: {
                    m_sheet_objects.emplace_back(new sheet::Overlay(m_window->w(), m_window->h()));
                    break;
                }
                default: break;
            }
        }

        bool transition_sheet(sheet::Object* sheet) {
            if (!sheet) return false;

            sheet::cType from = sheet->from();
            sheet::cType to   = sheet->to();

            if (to == sheet::Type::none) return false;

            //console::log("App::transition_sheet() num sheets: ", m_sheet_objects.size(), "\n");

                        
            for (auto it = m_sheet_objects.begin(); it != m_sheet_objects.end(); ++it) {
                if ((*it) and sheet == (*it)) {
                    console::log("App::transition_sheet() from: ", sheet::to_string(sheet->type()), " to: ", sheet::to_string(to), "\n");

                    start::cInfo start_info = sheet->start_info();

                    delete (*it);
                    switch (to) {
                        case sheet::Type::game: {
                            m_level_path = LevelConfig::level_path(sheet->start_info().type);

                            if (m_level_path.empty()) {
                                m_level_path = sheet::game::read_save(0);
                                console::log("App::transistion_sheet() read_player_save(): ", m_level_path, "\n");
                                if (m_level_path.empty()) {
                                    console::log("App::transition_sheet() level path empty!\n");
                                    m_level_path = "res/level/test.bin";
                                }
                            }
                            LevelConfig::load(m_level_path);
                            LevelConfig::stop_music();

                            (*it) = new sheet::Game(m_window->w(), m_window->h(), m_level_path, start_info);
                            break;
                        }
                        case sheet::Type::edit: {
                            (*it) = new sheet::Edit(m_window->w(), m_window->h(), m_level_path);
                            break;
                        }
                        case sheet::Type::menu_options: {
                            (*it) = new sheet::MenuOptions(m_window->w(), m_window->h());
                            break;
                        }
                        case sheet::Type::menu_start: {
                            (*it) = new sheet::MenuStart(m_window->w(), m_window->h());
                            break;
                        }
                        default: {
                            console::error("App::transition_sheet() from: ", sheet::to_string(sheet->type()), " to: ", sheet::to_string(to), " failed \n");
                            return false;
                            break;
                        }
                    }

                    (*it)->prev(from);

                    (*it)->from(sheet::Type::none);
                    (*it)->to(sheet::Type::none);

                    console::log("App::transition_sheet() num sheets: ", m_sheet_objects.size(), "\n");
                    return true;
                }
            }
            return false;
        }
        void run() {
            //U32 highest_fps = 0;

            //U64 seconds_timer = 0;
            cI64 frames_until_update = 1000000000 / 60;
            //cF32 frames_until_update = 1.0F / 60.0F;
            I64  frames = frames_until_update;

            auto last_time = std::chrono::steady_clock::now();
            std::chrono::steady_clock::duration   delta_time;


            while (m_window->is_open()) {
                //seconds_timer += std::chrono::duration_cast<std::chrono::microseconds>(delta_time).count();
                //if (seconds_timer >= 1000000) {
                    //console::log("hello ", std::chrono::duration_cast<std::chrono::microseconds>(delta_time).count(), "\n");
                    //seconds_timer = 0;
                //}

                input::handle_events(m_window);

                if (!m_window->is_in_focus()) {
                    continue;
                }

                m_window->clear();

                F32 time_left_unlocked = 0.0F;
                for (auto& sheet : m_sheet_objects) {
                    if (!sheet) continue;
                    sheet->update_unlocked(1.0F);
                    
                    if (sheet->time_left_unlocked() > 0) {
                        time_left_unlocked = (F32)sheet->time_left_unlocked();

                        cF32 step = 255.0F / (F32)sheet->time_to_unlock();
                        cF32 amount = 255.0F - (time_left_unlocked * step);
                        //console::log("App::run() amount: ", amount, "\n");

                        cF32 r = std::clamp(amount, 0.0F, 255.0F);
                        cF32 g = std::clamp(amount, 0.0F, 255.0F);
                        cF32 b = std::clamp(amount, 0.0F, 255.0F);
                        Color c{ (U8)r, (U8)g, (U8)b };
                        m_window->screen_color(c);
                        continue;
                    }
                }

                //if (time_left_unlocked > 0.0F) {
                //    //console::log("time_left_unlocked: ", time_left_unlocked, "\n");
                //    std::vector<std::thread> threads;
                //    threads.emplace_back([] { transform::update(); });
                //    threads.emplace_back([] {      anim::update(); });
                //    threads.emplace_back([] {    sprite::update(); });
                //    threads.emplace_back([] {      line::update(); });
                //    threads.emplace_back([] {      aabb::update(); });
                //    for (auto& thread : threads) {
                //        if (thread.joinable()) {
                //            thread.join();
                //        }
                //    }

                //    for (U8 layer = 0; layer < 3; ++layer) {                        
                //        sprite::draw_bg_in_layer(m_window, layer);
                //    }
                //    for (auto& sheet : m_sheet_objects) {
                //        //sheet->update(1.0F);
                //        const auto& layers = sheet->get_visible_layers();
                //        for (U8 layer : layers) {
                //            sprite::draw_in_layer(m_window, layer);
                //            line::draw_in_layer(m_window, layer);

                //            if (sheet->is_to_draw_aabb()) {
                //                line::draw_aabb_in_layer(m_window, layer);
                //            }
                //        }
                //    }

                //    m_window->display();
                //    continue;
                //}
            

                //line::screen_color(m_window->screen_color());

                if (frames >= frames_until_update) {                    
                    frames = 0;
                    cF32 time_step = std::chrono::duration_cast<std::chrono::nanoseconds>(delta_time).count() / 1000000000.0F;

                    //m_layers_to_draw.clear();
                    std::vector<std::thread> threads;

                    for (auto& sheet : m_sheet_objects) {
                        if (!sheet) continue;
                        threads.emplace_back(std::thread([&]() {                            
                            sheet->update(time_step);
                            //m_layers_to_draw.insert(sheet->get_visible_layers().begin(), sheet->get_visible_layers().end());
                            if (sheet->is_to_change_view()) {
                                sheet->is_to_change_view(false);
                                m_window->view(sheet->view());
                            } else {
                                sheet->view(m_window->view());
                            }
                            if (sheet->is_to_save_game()) {
                                sheet->is_to_save_game(false);
                                if (m_time_left_player_save == 0) {
                                    m_time_left_player_save = m_time_to_player_save;
                                    sheet::game::write_save(0);
                                }
                            }
                            if (sheet->is_to_transition()) {
                                std::unique_lock<std::mutex> transition_lock(s_transition_mutex);
                                transition_sheet(sheet);
                                sheet->is_to_transition(false);
                                console::log("app::App::run() sheet after: ", to_string(sheet->type()), "\n");
                            }
                            })
                        );
                    }
                    for (auto& thread : threads) {
                        if (thread.joinable()) {
                            thread.join();
                        }
                    }
                    threads.clear();

                    threads.emplace_back([] { transform::update(); });
                    threads.emplace_back([] {    health::update(); });
                    threads.emplace_back([] {      anim::update(); });
                    threads.emplace_back([] {    sprite::update(); });
                    threads.emplace_back([] {      line::update(); });
                    threads.emplace_back([] {      aabb::update(); });
                    for (auto& thread : threads) {
                        if (thread.joinable()) {
                            thread.join();
                        }
                    }

                    if (m_time_left_player_save > 0) {
                        --m_time_left_player_save;
                    }

                    input::mouse_moved = false;
                }


                for (U8 layer = 0; layer < 3; ++layer) {
                    //const auto bg_sprites_in_layer = sprite::bg_ids_in_layer(layer);
                    //for (const auto& i : bg_sprites_in_layer) {
                    //    sprite::draw(m_window, i);
                    //}
                    sprite::draw_bg_in_layer(m_window, layer);
                }

                //for (auto& sheet : m_sheet_objects) {
                //    for (auto& layer : sheet->get_visible_layers()) {
                //        //console::log("layer: ", (int)layer, "\n");
                //        if (sheet) sheet->draw(m_window, layer);
                //    }
                //}
                for (auto& sheet : m_sheet_objects) {
                    const auto& layers = sheet->get_visible_layers();
                    for (U8 layer : layers) {
                        sprite::draw_in_layer(m_window, layer);
                        line::draw_in_layer(m_window, layer);

                        if (sheet->is_to_draw_aabb()) {
                            line::draw_aabb_in_layer(m_window, layer);
                        }
                    }
                }

                m_window->display();

                auto current_time = std::chrono::steady_clock::now();
                delta_time = current_time - last_time;

                frames += std::chrono::duration_cast<std::chrono::nanoseconds>(delta_time).count();
                last_time = current_time;

                if (!s_is_running) {
                    m_window->close();
                }
            }
        }
    };


}