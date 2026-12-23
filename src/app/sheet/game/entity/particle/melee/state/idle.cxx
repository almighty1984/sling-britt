module app.game.entity.particle.melee;

namespace entity {
    void ParticleMelee::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            //console::log("run this\n");

            if (m_parent and m_parent->state() != state::Type::sling) {
                sound_position("idle", { position().x - app::config::extent().x / 2.0F,
                                         position().y - app::config::extent().y / 2.0F });
                sound_play("idle");
            }
        }

        for (auto& i : m_aabbs) {
            if (velocity().x < 0.0F) {
                if (aabb::name(i) == aabb::Name::right) {
                    aabb::is_active(i, false);
                }
            }
            if (velocity().x > 0.0F) {
                if (aabb::name(i) == aabb::Name::left) {
                    aabb::is_active(i, false);
                }
            }
        }

        if (m_parent and m_parent->state() == state::Type::sling) {            
            sound_stop("idle");
        }

        F32 radians = std::atan2f(velocity().y, velocity().x);
        if (radians < 0.0F) radians += (2 * std::numbers::pi);
        cF32 degrees = radians * (180 / std::numbers::pi);
        sprite_angle(degrees);
        sprite_is_leftward(false);
        sprite_is_upended(false);
    }
}