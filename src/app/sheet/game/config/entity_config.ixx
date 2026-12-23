export module app.game.config.entity;
import core.console;
import core.types;
import std;

export namespace entity {
    class Config {
        U16 m_time_to_be_alive = U16_MAX,
            m_time_to_bounce = 20,
            m_time_to_be_dead = 0,
            m_time_to_remove_input = 1,
            m_time_to_have_enemies = 1000,
            m_time_to_hurt = 10,
            m_time_to_interact = 10,
            m_time_to_melee = 8,
            m_time_to_rise = 10,
            m_time_to_spawn_sense = 10,
            m_time_to_turn = 10;
        F32 m_rotation_speed_limit = 1.0F,
            m_rotation_acc = 0.0F,
            m_rotation_dec = 0.0F,
            m_strength = 1.0F,
            m_weight = 1.0F;
        bool m_is_rotation_clockwise = false;

    public:
        U16 time_to_be_alive()       const { return m_time_to_be_alive;     } void time_to_be_alive(cU16 t)     { m_time_to_be_alive     = t; }
        U16 time_to_remove_input()   const { return m_time_to_remove_input; } void time_to_remove_input(cU16 t) { m_time_to_remove_input = t; }
        U16 time_to_bounce()         const { return m_time_to_bounce;       } void time_to_bounce(cU16 t)       { m_time_to_bounce       = t; }
        U16 time_to_be_dead()        const { return m_time_to_be_dead;      } void time_to_be_dead(cU16 t)      { m_time_to_be_dead      = t; }
        U16 time_to_have_enemies()   const { return m_time_to_have_enemies; } void time_to_have_enemies(cU16 t) { m_time_to_have_enemies = t; }
        U16 time_to_hurt()           const { return m_time_to_hurt;         } void time_to_hurt(cU16 t)         { m_time_to_hurt         = t; }
        U16 time_to_interact()       const { return m_time_to_interact;     } void time_to_interact(cU16 t)     { m_time_to_interact     = t; }
        U16 time_to_melee()          const { return m_time_to_melee;        } void time_to_melee(cU16 t)        { m_time_to_melee        = t; }
        U16 time_to_rise()           const { return m_time_to_rise;         } void time_to_rise(cU16 t)         { m_time_to_rise         = t; }
        U16 time_to_spawn_sense()    const { return m_time_to_spawn_sense;  } void time_to_spawn_sense(cU16 t)  { m_time_to_spawn_sense  = t; }
        U16 time_to_turn()           const { return m_time_to_turn;         } void time_to_turn(cU16 t)         { m_time_to_turn         = t; }
                                                                            
        F32 rotation_speed_limit()   const { return m_rotation_speed_limit; } void rotation_speed_limit(cF32 l) { m_rotation_speed_limit = l; }
        F32 rotation_acc()           const { return m_rotation_acc;         } void rotation_acc(cF32 a)         { m_rotation_acc         = a; }
        F32 rotation_dec()           const { return m_rotation_dec;         } void rotation_dec(cF32 d)         { m_rotation_dec         = d; }

        bool is_rotation_clockwise() const { return m_is_rotation_clockwise;} void is_rotation_clockwise(bool q){ m_is_rotation_clockwise = q;}

        F32 strength()               const { return m_strength;             } void strength(cF32 s)             { m_strength = s;             }
        F32 weight()                 const { return m_weight;               } void weight(cF32 w)               { m_weight = w;               }
    };
    using cConfig = const Config;

    Config parse_config(const std::string& text) {
        const std::size_t config_label = text.find("Config", 0);
        if (config_label == std::string::npos or text.find("{", config_label) == std::string::npos) {
            return {};
        }
        Config config{};
        const std::size_t config_open = text.find("{", config_label) + 1;
        const std::size_t config_close = text.find("\n}", config_open);
        if (config_close == std::string::npos) return {};

        const std::size_t time_to_be_alive_label = text.find("time_to_be_alive", config_open);
        if (time_to_be_alive_label < config_close) {
            const std::size_t end_line = text.find("\n", time_to_be_alive_label);
            std::size_t value_start = text.find("=", time_to_be_alive_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.time_to_be_alive(std::stoi(text.substr(value_start, end_line - value_start)));
                //console::log(config.time_to_be_alive(), "\n");
            }
        }
        const std::size_t time_to_be_dead_label = text.find("time_to_be_dead", config_open);
        if (time_to_be_dead_label < config_close) {
            const std::size_t end_line = text.find("\n", time_to_be_dead_label);
            std::size_t value_start = text.find("=", time_to_be_dead_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.time_to_be_dead(std::stoi(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t time_to_remove_input_label = text.find("time_to_remove_input", config_open);
        if (time_to_remove_input_label < config_close) {
            const std::size_t end_line = text.find("\n", time_to_remove_input_label);
            std::size_t value_start = text.find("=", time_to_remove_input_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.time_to_remove_input(std::stoi(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t time_to_hurt_label = text.find("time_to_hurt", config_open);
        if (time_to_hurt_label < config_close) {
            const std::size_t end_line = text.find("\n", time_to_hurt_label);
            std::size_t value_start = text.find("=", time_to_hurt_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.time_to_hurt(std::stoi(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t time_to_spawn_sense_label = text.find("time_to_spawn_sense", config_open);
        if (time_to_spawn_sense_label < config_close) {
            const std::size_t end_line = text.find("\n", time_to_spawn_sense_label);
            std::size_t value_start = text.find("=", time_to_spawn_sense_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.time_to_spawn_sense(std::stoi(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t rotation_speed_limit_label = text.find("rotation_speed_limit", config_open);
        if (rotation_speed_limit_label < config_close) {
            const std::size_t end_line = text.find("\n", rotation_speed_limit_label);
            std::size_t value_start = text.find("=", rotation_speed_limit_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.rotation_speed_limit(std::stof(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t rotation_acc_label = text.find("rotation_acc", config_open);
        if (rotation_acc_label < config_close) {
            const std::size_t end_line = text.find("\n", rotation_acc_label);
            std::size_t value_start = text.find("=", rotation_acc_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.rotation_acc(std::stof(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t rotation_dec_label = text.find("rotation_dec", config_open);
        if (rotation_dec_label < config_close) {
            const std::size_t end_line = text.find("\n", rotation_dec_label);
            std::size_t value_start = text.find("=", rotation_dec_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.rotation_dec(std::stof(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t is_rotation_clockwise_label = text.find("is_rotation_clockwise", config_open);
        if (is_rotation_clockwise_label < config_close) {
            const std::size_t end_line = text.find("\n", is_rotation_clockwise_label);
            std::size_t value_start = text.find("=", is_rotation_clockwise_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;                
                auto val = text.substr(value_start, end_line - value_start);
                config.is_rotation_clockwise(val == "true" or val == "1");
            }
        }
        const std::size_t weight_label = text.find("weight", config_open);
        if (weight_label < config_close) {
            const std::size_t end_line = text.find("\n", weight_label);
            std::size_t value_start = text.find("=", weight_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.weight(std::stof(text.substr(value_start, end_line - value_start)));
            }
        }
        const std::size_t strength_label = text.find("strength", config_open);
        if (strength_label < config_close) {
            const std::size_t end_line = text.find("\n", strength_label);
            std::size_t value_start = text.find("=", strength_label);
            if (value_start < end_line) {
                ++value_start;
                while (text.at(value_start) == '	' or text.at(value_start) == ' ') ++value_start;
                config.strength(std::stof(text.substr(value_start, end_line - value_start)));
            }
        }
        return config;
    }
}