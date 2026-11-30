export module app.game.entity.particle.sense;
import app.game.camera;
import core.console;
import app.game.entity;
import app.game.entity.particle;

export namespace entity {
    class ParticleSense : public Particle {
    public:
        ParticleSense() {
            m_type = Type::particle_sense;
        }
        void collide_x(aabb::cInfo our, aabb::cInfo other) override;
        void collide_y(aabb::cInfo our, aabb::cInfo other) override;


        //void state_dead(cF32 dt) override {
        //    velocity({});
        //    m_is_to_erase = true;
        //}
    };
}