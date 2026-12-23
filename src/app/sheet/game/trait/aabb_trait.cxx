module app.game.trait.aabb;
import app.game.aabb;
import app.game.entity;

namespace aabb {
    template<typename T>
    I32 Trait<T>::aabb(aabb::cName name) {
        for (auto& i : m_aabbs) {
            if (aabb::name(i) == name) {
                return i;
            }
        }
        return -1;
    }

    template<typename T> Color Trait<T>::aabb_color(aabb::cName name)      { return aabb::color(aabb(name)); }
    template<typename T> RectF Trait<T>::aabb_rect(aabb::cName name)       { return aabb::rect(aabb(name)); }
    template<typename T> RectF Trait<T>::aabb_start_rect(aabb::cName name) { return aabb::start_rect(aabb(name)); }
    template<typename T> bool  Trait<T>::aabb_is_active(aabb::cName name)  { return aabb::is_active(aabb(name)); }

    template<typename T>
    void Trait<T>::aabb_rect(aabb::cName name, cRectF rect) {
        aabb::rect(aabb(name), rect);
    }
    template class Trait<entity::Object>;
}
