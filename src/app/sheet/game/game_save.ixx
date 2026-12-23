export module app.game.save;
import app.config;
import core.console;
import core.types;
import std;

static inline std::vector<std::filesystem::path>                s_visited_levels;
static inline std::map<std::filesystem::path, std::vector<U16>> s_picked_coins;

static inline std::filesystem::path s_current_level_path;

export namespace sheet::game {
    void clear_current_save_data() {
        console::log("state::game::clear_current_save_data()\n");
        s_visited_levels.clear();
        s_picked_coins.clear();
    }

    std::filesystem::path& current_level_path() { return s_current_level_path; }
    void current_level_path(const std::filesystem::path& level_path) {
        s_current_level_path = level_path;
    }

    std::vector<std::filesystem::path>& visited_levels() { return s_visited_levels; }

    std::vector<U16>& picked_coins_in_current_level() { return s_picked_coins[s_current_level_path]; };

    bool add_visited_level(const std::filesystem::path level_path) {
        if (level_path.empty()) {
            console::error("state::game::add_visited_level() level path empty!\n");
            return false;
        }
        //s_current_level_path = level_path;
        for (auto& i : s_visited_levels) {
            if (i.compare(level_path) == 0) {
                console::log("state::game::add_visited_level() level path aldready added\n");
                return false;
            }
        }
        s_visited_levels.push_back(level_path);
        std::sort(s_visited_levels.begin(), s_visited_levels.end());
        return true;
    }

    bool add_picked_coin(cU16 n) {
        if (s_current_level_path.empty()) {
            console::error("state::game::add_picked_coin() level path empty!\n");
            return false;
        }
        for (auto& i : s_picked_coins[s_current_level_path]) {
            if (i == n) {
                console::log("state::game::add_picked_coin() aldready added\n");
                return false;
            }
        }
        s_picked_coins[s_current_level_path].push_back(n);
        std::sort(s_picked_coins[s_current_level_path].begin(), s_picked_coins[s_current_level_path].end());
        //++s_num_coins;
        return true;
    }
    bool is_coin_picked(cU16 n) {
        if (s_current_level_path.empty()) {
            console::error("state::game::is_coin_picked() level path empty!\n");
            return false;
        }
        for (auto& i : s_picked_coins[s_current_level_path]) {
            if (i == n) {
                return true;
            }
        }
        return false;
    }



    std::string read_save(cU8 slot) {
        const std::filesystem::path save_path = "res/save/" + std::to_string(slot) + ".bin";
        std::ifstream in_file(save_path, std::ios::in | std::ios::binary);
        if (!in_file.is_open()) {
            console::error("sheet::game::read_save() can't open save ", (int)slot, "\n");
            return {};
        }
        s_visited_levels.clear();
        s_picked_coins.clear();

        char level_path[32]{};
        app::config::read_bin(in_file, level_path);
        level_path[31] = '\0';

        U16 num_visited_levels = 0;
        app::config::read_bin(in_file, num_visited_levels);
        
        console::log("sheet::game::read_save() level path: ", level_path, "\n");

        for (U16 i = 0; i < num_visited_levels; ++i) {
            char visited_level_array[32]{0};
            app::config::read_bin(in_file, visited_level_array);
            visited_level_array[31] = '\0';

            std::string visited_level_str = visited_level_array;
            std::size_t end_pos = visited_level_str.find(".bin");

            console::log("sheet::game::read_save() visited_level_str: ", visited_level_str, "\n");
            if (end_pos != std::string::npos) {                
                end_pos += 4;
                visited_level_str.resize(end_pos);
                add_visited_level(visited_level_str);
            }
            console::log("sheet::game::read_save() visited_level_str: ", visited_level_str, "\n\n");
            
            //s_num_visited_screens_level = 0;
            //in_file.read((i8*)&s_num_visited_screens_level, sizeof(U8));
            //U8 visited_screen = 0;
            //for (U8 j = 0; j < s_num_visited_screens_level; ++j) {
                //inFile.read((i8*)&visited_screen, sizeof(U8));
                //SavesManager::add_visited_screen(level_path, (int)visited_screen);
            //}
            U16 num_picked_coins_in_level = 0;            
            app::config::read_bin(in_file, num_picked_coins_in_level);
            U16 picked_coin = 0;
            for (U16 j = 0; j < num_picked_coins_in_level; ++j) {                
                app::config::read_bin(in_file, picked_coin);
                s_current_level_path = visited_level_str;
                add_picked_coin((int)picked_coin);
            }
        }
        s_current_level_path = level_path;
        return std::string(level_path);
    }
    void write_save(cU8 slot) {
        char level_path[32] = "res/level/test.bin";
        if (!s_current_level_path.empty()) {
            s_current_level_path.string().copy(level_path, 32);
        }

        std::ofstream out_file("res/save/0.bin", std::ios::out | std::ios::binary);
        if (!out_file.is_open()) {
            console::error("sheet::game::write_save() can't write save ", (int)slot, "\n");
            return;
        }
        
        out_file.write(level_path, sizeof(char) * 32);

        U16 num_visited_levels = (U16)s_visited_levels.size();
        out_file.write(reinterpret_cast<char*>(&num_visited_levels), sizeof(U16));

        for (auto& visited_level_path : s_visited_levels) {
            std::string visited_level_str = visited_level_path.string();

            console::log("sheet::game::write_save() visited_level_str: ", visited_level_str, "\n");

            std::size_t end_pos = visited_level_str.find(".bin");
            if (end_pos == std::string::npos) {
                console::error("sheet::game::write_save() visited level path invalid\n");
                break;
            }
            end_pos += 4;
            if (end_pos > 31) {
                console::error("sheet::game::write_save() visited level path too long\n");
            }
            visited_level_str.resize(end_pos);

            char visited_level_c_str[32]{ 0 };
            std::memcpy(visited_level_c_str, visited_level_str.c_str(), visited_level_str.size());
            
            app::config::write_bin(out_file, visited_level_c_str);

            U16 num_picked_coins_in_level = 0;
            if (const auto it = s_picked_coins.find(visited_level_path); it != s_picked_coins.end()) {
                const auto& picked_coins_in_level = it->second;            
                num_picked_coins_in_level = (U16)picked_coins_in_level.size();
                app::config::write_bin(out_file, num_picked_coins_in_level);

                for (cU16 picked_coin : picked_coins_in_level) {
                    app::config::write_bin(out_file, picked_coin);
                }
            } else {                
                app::config::write_bin(out_file, num_picked_coins_in_level);
            }
        }
    }
}