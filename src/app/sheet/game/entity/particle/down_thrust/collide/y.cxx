module app.game.entity.particle.down_thrust;

namespace entity {    
    void ParticleDownThrust::collide_y(cAABBInfo our, cAABBInfo other) {
        collide_x(our, other);
    }
}