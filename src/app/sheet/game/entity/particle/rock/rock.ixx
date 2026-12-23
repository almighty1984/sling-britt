export module app.game.entity.particle.rock;
import app.game.aabb;
import app.config;
import app.game.entity.particle;
import app.game.trait.aabb;
import core.console;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class ParticleRock : public Particle {
    public:
        ParticleRock() {
            m_type = Type::particle_rock;
            m_state = m_next_state = m_start_state = state::Type::idle;
        }
        const char* class_name() override { return "entity::ParticleRock"; }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        bool hurt(Object* culprit) override;

        void state_idle(cF32 dt) override;
        void state_dead(cF32 dt) override;
    };
}