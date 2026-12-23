module app.game.entity.bridge;

namespace entity {
    void Bridge::collide_x(cAABBInfo our, cAABBInfo other) {
        collide_y(our, other);
    }
}