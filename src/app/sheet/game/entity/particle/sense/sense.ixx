export module app.game.entity.particle.sense;
import app.game.aabb;
import app.game.camera;
import app.game.entity;
import app.game.entity.particle;
import core.console;
import core.types;
import std;

export namespace entity {
    class ParticleSense : public Particle {
    public:
        ParticleSense() {
            m_type = Type::particle_sense;
        }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;


        //void state_dead(cF32 dt) override {
        //    velocity({});
        //    m_is_to_erase = true;
        //}
    };
}