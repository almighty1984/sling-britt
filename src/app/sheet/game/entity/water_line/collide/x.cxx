module app.game.entity.water_line;

namespace entity {
    void WaterLine::collide_x(cAABBInfo our, cAABBInfo other) {
        //if (other.owner and other.owner->type() == Type::player) {
        collide_y(our, other);
        //}
    }
}