export module app.game.aabb;
import core.console;
import core.line;
import core.sprite;
import app.game.entity;
import core.types;
import core.transform;
import core.window;
import std;

template<typename T>
class AABB {
    I32 m_id = -1;
    bool m_is_active = true;

    I32 m_transform = -1;

    I32 m_up_line    = -1,
        m_down_line  = -1,
        m_left_line  = -1,
        m_right_line = -1;

    RectF m_rect       = { 0.0F, 0.0F, 0.0F, 0.0F },
          m_start_rect = { 0.0F, 0.0F, 0.0F, 0.0F };

    Vec2F m_prev_position = {};
    Vec2F m_velocity = {};

    Color m_color       = { 0, 0, 0 },
          m_start_color = { 0, 0, 0 };

    T* m_owner = nullptr;
    //U16 time_left_colliding = 0;

    aabb::Name m_name = aabb::Name::none;

public:
    I32 id()                const { return m_id;        } void id(cI32 id)              { m_id = id;           }
    I32 transform()         const { return m_transform; } void transform(cI32 id)       { m_transform = id;    }
        
    entity::Object* owner() const { return m_owner;     } void owner(entity::Object* o) { m_owner = o;         }
    aabb::Name name()       const { return m_name;      } void name(aabb::cName n)      { m_name = n;          }

    AABB() = delete;
    AABB(cI32 transform, cRectF rect) {
        m_transform = transform;
        m_rect = rect;        
        m_start_rect = rect;

        m_up_line = line::make({ rect.x, rect.y }, { rect.x + rect.w, rect.y });
        m_down_line = line::make({ rect.x, rect.y + rect.h }, { rect.x + rect.w, rect.y + rect.h });
        m_left_line = line::make({ rect.x, rect.y }, { rect.x,          rect.y + rect.h });
        m_right_line = line::make({ rect.x + rect.w, rect.y }, { rect.x + rect.w, rect.y + rect.h });

        line::layer(m_up_line, NUM_VISIBLE_LAYERS - 1);
        line::layer(m_down_line, NUM_VISIBLE_LAYERS - 1);
        line::layer(m_left_line, NUM_VISIBLE_LAYERS - 1);
        line::layer(m_right_line, NUM_VISIBLE_LAYERS - 1);
        line::transform(m_up_line, m_transform);
        line::transform(m_down_line, m_transform);
        line::transform(m_left_line, m_transform);
        line::transform(m_right_line, m_transform);
        line::is_aabb(m_up_line, true);
        line::is_aabb(m_down_line, true);
        line::is_aabb(m_left_line, true);
        line::is_aabb(m_right_line, true);        
    }
    ~AABB() {
        line::erase(m_up_line);
        line::erase(m_down_line);
        line::erase(m_left_line);
        line::erase(m_right_line);
        m_transform = -1;
    }
       
    bool is_active() const { return m_is_active; }    
    void is_active(bool q) {
        m_is_active = q;
        line::is_hidden(m_up_line, !q);
        line::is_hidden(m_down_line, !q);
        line::is_hidden(m_left_line, !q);
        line::is_hidden(m_right_line, !q);
    }
    RectF rect() const { return m_rect; }
    void rect_x(cF32 x) {
        m_rect.x = x;
        rect(m_rect);
    }
    void rect_y(cF32 y) {
        m_rect.y = y;
        rect(m_rect);
    }
    void rect_w(cF32 w) {
        m_rect.w = w;
        rect(m_rect);
    }
    void rect_h(cF32 h) {
        m_rect.h = h;
        rect(m_rect);
    }
    
    void rect(cRectF rect) {        
        m_rect = rect;
        line::set(m_up_line,    { rect.x, rect.y }, { rect.x + rect.w, rect.y });
        line::set(m_down_line,  { rect.x, rect.y + rect.h }, { rect.x + rect.w, rect.y + rect.h });
        line::set(m_left_line,  { rect.x, rect.y }, { rect.x,          rect.y + rect.h });
        line::set(m_right_line, { rect.x + rect.w, rect.y }, { rect.x + rect.w, rect.y + rect.h });
    }
    RectF start_rect() const { return m_start_rect; }   void start_rect(cRectF r) { m_start_rect = r; }

    cVec2F UL() { return transform::position(m_transform) + Vec2F{ m_rect.x,  m_rect.y }; }
    cVec2F UR() { return transform::position(m_transform) + Vec2F{ m_rect.x + m_rect.w, m_rect.y }; }
    cVec2F DL() { return transform::position(m_transform) + Vec2F{ m_rect.x,  m_rect.y + m_rect.h }; }
    cVec2F DR() { return transform::position(m_transform) + Vec2F{ m_rect.x + m_rect.w, m_rect.y + m_rect.h }; }

    cVec2F center() { return transform::position(m_transform) + Vec2F{ m_rect.x + m_rect.w / 2.0F, m_rect.y + m_rect.h / 2.0F }; }

    const std::vector<Vec2F> points() {
        return { UL(), UR(), DL(), DR() };
    }

    Color color() const { return m_color; }    
    void color(Color c) {
        m_color = c;
        line::color(m_up_line, c);
        line::color(m_down_line, c);
        line::color(m_left_line, c);
        line::color(m_right_line, c);
    }
    Color start_color() const { return m_start_color; }
    void start_color(Color c) {
        m_start_color = c;
        line::start_color(m_up_line, c);
        line::start_color(m_down_line, c);
        line::start_color(m_left_line, c);
        line::start_color(m_right_line, c);
    }

    Vec2F velocity() const { return m_velocity; }

    void update() {
        cVec2F position = { m_rect.x, m_rect.y };
        m_velocity = position - m_prev_position;
        m_prev_position = position;

        /*if (time_left_colliding > 0) {
            --time_left_colliding;
            color({ 255,0,0 });
        } else {
            color(start_color());
        }*/

        /*if (overlap != 0.0F) {
            color = { 255,0,0 };
            console::log("overlap: ", overlap.x, " ", overlap.y, "\n");
            overlap = 0.0F;
        }
        else {
            color = start_color;
        }*/
        /*line::color(m_up_line, color);
        line::color(m_down_line, color);
        line::color(m_left_line, color);
        line::color(m_right_line, color);*/

        //console::log("color: ", (int)color.r, "\n");

        /*for (auto& i : quad_tree_node_ids) {
            console::log("id: ", i, "\n");
        }*/
    }

    void draw(std::unique_ptr<Window>& window) {
        if (!m_is_active) return;

        line::draw(window, m_up_line);
        line::draw(window, m_down_line);
        line::draw(window, m_left_line);
        line::draw(window, m_right_line);
    }
};



export using  AABBInfo  = aabb::BaseInfo<entity::Object>;
export using cAABBInfo  = const AABBInfo;


std::vector<AABB<entity::Object>*> s_aabbs;
std::vector<I32>                   s_unused_ids;

export namespace aabb {
    constexpr bool is_valid(std::size_t i) { return (i >= 0 and i < s_aabbs.size() and s_aabbs.at(i)) ? true : false; }

    std::size_t  size() { return s_aabbs.size(); }

    std::vector<AABB<entity::Object>*>& get_aabbs() { return s_aabbs; }

    std::vector<I32> active_ids() {
        std::vector<I32> ids{};
        for (auto& i : s_aabbs) {
            if (i and i->is_active()) {
                ids.push_back(i->id());
            }
        }
        return ids;
    }

    Color            color(cI32 i)       { return is_valid(i) ? s_aabbs.at(i)->color()       :    Color{}; }
    Color            start_color(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->start_color() :    Color{}; }
    RectF            rect(cI32 i)        { return is_valid(i) ? s_aabbs.at(i)->rect()        :    RectF{}; }
    RectF            start_rect(cI32 i)  { return is_valid(i) ? s_aabbs.at(i)->start_rect()  :    RectF{}; }
    F32              w(cI32 i)           { return is_valid(i) ? s_aabbs.at(i)->rect().w      :       0.0F; }
    F32              h(cI32 i)           { return is_valid(i) ? s_aabbs.at(i)->rect().h      :       0.0F; }
    bool             is_active(cI32 i)   { return is_valid(i) ? s_aabbs.at(i)->is_active()   :      false; }
    Name             name(cI32 i)        { return is_valid(i) ? s_aabbs.at(i)->name()        : Name::none; }
    entity::Object*  owner(cI32 i)       { return is_valid(i) ? s_aabbs.at(i)->owner()       :    nullptr; }
    //entity::Object* owner(cI32 i);
    Vec2F            velocity(cI32 i)    { return is_valid(i) ? s_aabbs.at(i)->velocity()    :    Vec2F{}; }

    Vec2F UL(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->UL() : Vec2F{}; }
    Vec2F UR(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->UR() : Vec2F{}; }
    Vec2F DL(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->DL() : Vec2F{}; }
    Vec2F DR(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->DR() : Vec2F{}; }
    Vec2F center(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->center() : Vec2F{}; }

    const std::vector<Vec2F> points(cI32 i) {
        return is_valid(i) ? s_aabbs.at(i)->points() : std::vector<Vec2F>{};
    }

    //Vec2U time_left_colliding(cI32 i) { return IS_VALID(i) ? s_aabbs.at(i)->time_left_colliding : Vec2U{}; }
    I32 transform(cI32 i) { return is_valid(i) ? s_aabbs.at(i)->transform() : -1; }

    void color(cI32 i, Color c)           { if (is_valid(i)) s_aabbs.at(i)->color(c);       }
    void start_color(cI32 i, Color c)     { if (is_valid(i)) s_aabbs.at(i)->start_color(c); }
    void rect(cI32 i, cRectF r)           { if (is_valid(i)) s_aabbs.at(i)->rect(r);        }
    void x(cI32 i, cF32 x)                { if (is_valid(i)) s_aabbs.at(i)->rect_x(x);      }
    void y(cI32 i, cF32 y)                { if (is_valid(i)) s_aabbs.at(i)->rect_y(y);      }
    void w(cI32 i, cF32 w)                { if (is_valid(i)) s_aabbs.at(i)->rect_w(w);      }
    void h(cI32 i, cF32 h)                { if (is_valid(i)) s_aabbs.at(i)->rect_h(h);      }
    void start_rect(cI32 i, cRectF r)     { if (is_valid(i)) s_aabbs.at(i)->start_rect(r);  }
    void is_active(cI32 i, bool q)        { if (is_valid(i)) s_aabbs.at(i)->is_active(q);   }
    void name(cI32 i, cName n)            { if (is_valid(i)) s_aabbs.at(i)->name(n);        }
    void owner(cI32 i, entity::Object* o) { if (is_valid(i)) s_aabbs.at(i)->owner(o);       }
    //void owner(cI32 i, entity::Object* o);

    //void time_left_colliding(cI32 i, cVec2U tv) { if (IS_VALID(i)) s_aabbs.at(i)->time_left_colliding   = tv; }
    //void time_left_colliding_x(cI32 i, cU16 tx) { if (IS_VALID(i)) s_aabbs.at(i)->time_left_colliding.x = tx; }
    //void time_left_colliding_y(cI32 i, cU16 ty) { if (IS_VALID(i)) s_aabbs.at(i)->time_left_colliding.y = ty; }

    I32 make(cI32 transform, cRectF rect) {
        AABB<entity::Object>* aabb = new AABB<entity::Object>(transform, rect);
        if (!s_unused_ids.empty()) {
            aabb->id(s_unused_ids.back());
            s_unused_ids.pop_back();
        } else {
            aabb->id(s_aabbs.size());
            s_aabbs.emplace_back(nullptr);
        }
        if (aabb->id() >= 0 and aabb->id() < s_aabbs.size() and s_aabbs.at(aabb->id())) {
            delete s_aabbs.at(aabb->id());
        }
        s_aabbs.at(aabb->id()) = aabb;
        return aabb->id();
    }
    bool erase(cI32 i) {
        if (!is_valid(i)) {
            //console::log("aabb::erase ", i, " can't do it\n");
            return false;
        }
        //console::log("aabb::erase ", i, "\n");
        delete s_aabbs.at(i);
        s_aabbs.at(i) = nullptr;
        s_unused_ids.emplace_back(i);
        return true;
    }
    void update() {
        for (auto& i : s_aabbs) {
            if (i) i->update();
        }
    }
    void draw(std::unique_ptr<Window>& window, cI32 i) {
        if (is_valid(i)) s_aabbs.at(i)->draw(window);
    }
    void clear() {
        for (std::size_t i = 0; i < s_aabbs.size(); ++i) {
            //console::log("aabb::clear erasing ", i, "\n");
            erase(i);            
        }
        s_aabbs.clear();
        s_unused_ids.clear();
    }

}
