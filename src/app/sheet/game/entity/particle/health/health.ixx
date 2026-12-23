export module app.game.entity.particle.health;
import app.game.entity.particle;
import app.game.aabb;
import app.game.health;
import app.game.trait.aabb;
import core.console;
import core.sound;
import core.types;
import std;

export namespace entity {
    class ParticleHealth : public Particle {
    public:
        ParticleHealth() {
            m_type = Type::particle_health;
            m_state = state::Type::idle;
        }
        void state_dead(cF32 dt) override;
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;
    };
}