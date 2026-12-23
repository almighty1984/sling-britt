export module app.game.entity.particle.pebble;
import app.config;
import app.game.entity.particle;
import app.game.aabb;
import app.game.trait.aabb;
import core.console;
import core.rng;
import core.sound;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class ParticlePebble : public Particle {
    public:
        ParticlePebble() {
            m_type = Type::particle_pebble;
        }
        void state_idle(cF32 dt) override {
            if (m_is_first_state_update) {
                m_is_first_state_update = false;
                //m_time_left_alive = m_config.time_to_be_alive + rng::integer(0, 50);
                //console::log(class_name(), "::state_idle() m_time_left_alive: ", m_time_left_alive, "\n");

                for (auto& i : m_aabbs) {
                    aabb::is_active(i, false);
                }
            }
            m_parent = nullptr;

            if (m_time_in_state <= 5) {
                ++m_time_in_state;
            }
            if (m_time_in_state == 5) {
                for (auto& i : m_aabbs) {
                    aabb::is_active(i, true);
                }
            }

            velocity_add_y(acceleration().y);

            if (velocity().x > acceleration().x or velocity().x < -acceleration().x or
                velocity().y > acceleration().y or velocity().y < -acceleration().y) {
                F32 radians = std::atan2f(velocity().y, velocity().x);
                if (radians < 0.0F) radians += (2 * std::numbers::pi);

                cF32 degrees = radians * 180 / std::numbers::pi;

                sprite::angle(m_sprite, degrees);
            }

            if (position().x < -8.0F or position().x > app::config::extent().x or
                position().y < -8.0F or position().y > app::config::extent().y) {
                m_is_to_erase = true;
            }
        }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;
    };
}