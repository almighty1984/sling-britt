export module app.game.trait.aabb;
import core.types;
import std;

export namespace aabb {
    template<typename T>
    struct BaseInfo {
        I32    id = -1;
        T*  owner = nullptr;
    };

    template<typename T>
    class Trait {
    protected:
        std::vector<I32> m_aabbs;
        constexpr bool is_valid(std::size_t i) { return (i >= 0 and i < m_aabbs.size()) ? true : false; }
    public:
        using Info = BaseInfo<T>;
        using cInfo = const Info;

        std::vector<I32>& aabbs() { return m_aabbs; } void aabbs(const std::vector<I32> ids) { m_aabbs = ids; }
        
        I32 aabb(aabb::cName name);
        Color aabb_color(aabb::cName name);
        RectF aabb_rect(aabb::cName name);
        RectF aabb_start_rect(aabb::cName name);
        bool  aabb_is_active(aabb::cName name);

        void aabb_rect(aabb::cName name, cRectF rect);

        virtual void collide_x(cInfo our, cInfo other) {}
        virtual void collide_y(cInfo our, cInfo other) {}
    };
}