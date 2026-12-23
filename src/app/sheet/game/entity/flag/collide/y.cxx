module app.game.entity.flag;

namespace entity {
    void Flag::collide_y(cAABBInfo our, cAABBInfo other) {
        collide_x(our, other);
    };
}