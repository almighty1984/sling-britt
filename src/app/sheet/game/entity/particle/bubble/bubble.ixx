export module app.game.entity.particle.bubble;
import app.game.entity.particle;
import app.game.aabb;
import app.game.trait.aabb;
import core.console;
import core.types;
import std;

export namespace entity {
    class ParticleBubble : public Particle {
    public:
        ParticleBubble() {
            m_type = Type::particle_bubble;
        }
        void state_idle(cF32 dt) override;
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;
    };
}