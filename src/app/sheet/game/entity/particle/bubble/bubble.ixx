export module app.game.entity.particle.bubble;
import core.console;
import app.game.entity.particle;
import app.game.aabb;

export namespace entity {
    class ParticleBubble : public Particle {
    public:
        ParticleBubble() {
            m_type = Type::particle_bubble;
        }
        void state_idle(cF32 dt) override;
        void collide_x(aabb::cInfo our, aabb::cInfo other) override;
        void collide_y(aabb::cInfo our, aabb::cInfo other) override;
    };
}