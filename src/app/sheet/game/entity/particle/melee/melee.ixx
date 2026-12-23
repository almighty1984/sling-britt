export module app.game.entity.particle.melee;
import app.config;
import app.game.entity;
import app.game.entity.particle;
import app.game.aabb;
import app.game.trait.aabb;
import core.console;
import core.sound;
import core.types;
import std;

export namespace entity {
    class ParticleMelee : public Particle {
    public:
        const char* class_name() override { return "entity::ParticleMelee"; }
        ParticleMelee() {
            m_type = Type::particle_melee;
            m_next_state = state::Type::idle;
        }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_idle(cF32 dt) override;
        void state_dead(cF32 dt) override;

        bool hurt(Object* culprit) override {
            if (!culprit or culprit->is_dead()) return false;

            //console::log(class_name(), "::hurt() culprit: ", to_string(culprit->type()), "\n");
            //console::log(class_name(), "::hurt() time to be dead: ", m_config.time_to_be_dead(), "\n");

            
            bool is_to_play_block_sound = false,
                 is_to_play_hit_sound   = false,
                 is_to_play_sling_sound = false;
            switch (culprit->type()) {
                case Type::bee: {
                    is_to_play_hit_sound = true;
                    break;
                }                 
                case Type::brick: {
                    is_to_play_block_sound = true;
                    break;
                }
                case Type::bee_hive:
                case Type::bug:
                case Type::frog:
                case Type::mole: {
                    m_time_left_alive = 0;
                    m_time_left_dead = m_config.time_to_be_dead();
                    is_to_play_hit_sound = true;
                    break;
                }
                case Type::sling: {                    
                    sound_stop("idle");                    
                    //m_time_left_alive = 0;
                    //m_time_left_dead = m_config.time_to_be_dead();
                    is_to_play_sling_sound = true;
                    break;
                }
                default: break;
            }
            if (is_to_play_block_sound or is_to_play_hit_sound or is_to_play_sling_sound) {
                cVec2F sound_pos = { position().x - app::config::extent().x / 2.0F,
                                     position().y - app::config::extent().y / 2.0F };
                if (is_to_play_block_sound) {
                    sound_position("block", sound_pos);
                    if (!sound_is_playing("block")) {
                        sound_play("block");
                    }
                }
                else if (is_to_play_hit_sound) {
                    sound_position("hit", sound_pos);
                    if (!sound_is_playing("hit")) {
                        sound_play("hit");
                    }
                }
                else if (is_to_play_sling_sound) {
                    sound_position("sling", sound_pos);
                    if (!sound_is_playing("sling")) {
                        sound_play("sling");
                    }
                }
            }
            return true;
        }
    };
}