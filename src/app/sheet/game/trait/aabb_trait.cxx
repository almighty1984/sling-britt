module app.game.trait.aabb;
import app.game.aabb;

namespace aabb {
    I32 Trait:: aabb(aabb::cName name) {
        for (auto& i : m_aabbs) {
            if (aabb::name(i) == name) {
                return i;
            }
        }
        return -1;
    }
    Color Trait::aabb_color(aabb::cName name)      { return aabb::color(aabb(name));      }
    RectF Trait::aabb_rect(aabb::cName name)       { return aabb::rect(aabb(name));       }
    RectF Trait::aabb_start_rect(aabb::cName name) { return aabb::start_rect(aabb(name)); }
    bool  Trait::aabb_is_active(aabb::cName name)  { return aabb::is_active(aabb(name));  }

    void Trait::aabb_rect(aabb::cName name, cRectF rect) {
        aabb::rect(aabb(name), rect);
    }
}