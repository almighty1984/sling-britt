export module app.game.entity.particle.health;
import core.console;
import app.game.entity.particle;
import app.game.aabb;
import core.sound;
import app.game.health;

export namespace entity {
    class ParticleHealth : public Particle {
    public:
        ParticleHealth() {
            m_type = Type::particle_health;
            m_state = state::Type::idle;
        }
        void state_dead(cF32 dt) override;
        void collide_x(aabb::cInfo our, aabb::cInfo other) override;
        void collide_y(aabb::cInfo our, aabb::cInfo other) override;
    };
}