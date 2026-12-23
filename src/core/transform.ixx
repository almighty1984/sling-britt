export module core.transform;
import core.console;
import core.types;
import std;

struct Transform {
    I32   id = -1;
    Vec2F position           = {   0.0F, 0.0F },
          start_position     = {   0.0F, 0.0F },
          velocity           = {   0.0F, 0.0F },
          start_velocity     = {   0.0F, 0.0F },
          move_velocity      = {   0.0F, 0.0F },          
          acceleration       = {   0.0F, 0.0F },
          start_acceleration = {   0.0F, 0.0F },
          deceleration       = {   0.0F, 0.0F },
          start_deceleration = {   0.0F, 0.0F },
          max_velocity       = { 100.0F, 100.0F },
          start_max_velocity = { 100.0F, 100.0F };
    void update() {
        //move_velocity = decelerate(move_velocity, deceleration);
        if (move_velocity != Vec2F(0.0F, 0.0F)) {
            move_velocity = clamp(move_velocity, max_velocity);
        }
        if (velocity != Vec2F(0.0F, 0.0F)) {
            velocity = decelerate(velocity, deceleration);
            velocity = clamp(velocity, max_velocity);
        }
        position += velocity + move_velocity;
    }
private:
    Vec2F clamp(Vec2F v, Vec2F limit) {
        if (limit == Vec2F{ 0.0F, 0.0F }) return v;
        if (v.x < 0.0F and v.x < -limit.x) {
            v.x = -limit.x;
            //v.x += acceleration.x;                
            /*if (v.x > -limit.x) {
                v.x = -limit.x;
            }*/
        } else if (v.x > 0.0F and v.x > limit.x) {
            v.x = limit.x;
            //v.x -= acceleration.x;                
            /*if (v.x < limit.x) {
                v.x = limit.x;
            }*/
        }
        if (v.y < 0.0F and v.y < -limit.y) {
            v.y = -limit.y;
            //v.y += acceleration.y;                
            /*if (v.y > -limit.y) {
                v.y = -limit.y;
            }*/
        } else if (v.y > 0.0F and v.y > limit.y) {
            v.y = limit.y;
            //v.y -= acceleration.y;                
            /*if (v.y < limit.y) {
                v.y = limit.y;
            }*/
        }
        return v;
    }
    Vec2F decelerate(Vec2F v, Vec2F amount) {
        if (v.x != 0.0F and amount.x != 0.0F) {
            if (v.x > 0.0F and v.x < amount.x or v.x < 0.0F and v.x > -amount.x) {
                v.x = 0.0F;
            } else {
                if (v.x > 0.0F) v.x -= amount.x;
                else if (v.x < 0.0F) v.x += amount.x;
            }
        }
        if (v.y != 0.0F and amount.y != 0.0F) {
            if (v.y > 0.0F and v.y < amount.y or v.y < 0.0F and v.y > -amount.y) {
                v.y = 0.0F;
            } else {
                if (v.y > 0.0F) v.y -= amount.y;
                else if (v.y < 0.0F) v.y += amount.y;
            }
        }
        return v;
    }
};

std::vector<Transform*> s_transforms;
std::vector<std::size_t>     s_unused;

I32 s_level_transform = -1;

export namespace transform {
    constexpr bool    is_valid(std::size_t i) { return (i >= 0 and i < s_transforms.size() and s_transforms.at(i)) ? true : false; }
    std::size_t  size()        { return s_transforms.size(); }
    std::size_t  unused_size() { return s_unused.size(); }

    // FIXME: doesn't work
    void remove_unused() {        
        console::log("transforms: ", s_transforms.size(), " unused: ", s_unused.size(), "\n");

        std::vector<Transform*> spared_used;
        std::vector<std::size_t>     spared_ids;

        for (auto& used : s_transforms) {            
            if (used) {
                //console::log("used: ", used->id, "\n");
                spared_used.emplace_back(used);
                spared_ids.emplace_back(spared_ids.size());
            }
        }

        for (auto& spared_id : spared_ids) {
            console::log("spared: ", spared_id, "\n");
        }

        for (std::size_t i = 0; i < spared_used.size(); ++i) {
            spared_used.at(i)->id = spared_ids.at(i);
        }

        s_transforms = spared_used;

        s_unused.clear();
    }

    I32  level_id()       { return s_level_transform; }
    void level_id(cI32 i) { s_level_transform = i; }
    bool is_level(cI32 i) { return is_valid(i) and i == s_level_transform; }

    I32 make() {
        Transform* object = new Transform;
        if (!s_unused.empty()) {
            object->id = s_unused.back();
            s_unused.pop_back();
            //console::log("transform::make unused: ", object->id, "\n");
            if (!s_transforms.empty() and object->id >= 0 and object->id < s_transforms.size() and s_transforms.at(object->id)) {
                delete s_transforms.at(object->id);
                //s_transforms.at(object->id) = nullptr;
            }
            s_transforms.at(object->id) = object;
        }
        else {
            object->id = s_transforms.size();
            //console::log("transform::make id: ", object->id, "\n");
            s_transforms.emplace_back(object);
        }
        return object->id;
    }

    Vec2F position(cI32 i)           { return is_valid(i) ? s_transforms.at(i)->position                                     : Vec2F{}; }    
    Vec2F start_position(cI32 i)     { return is_valid(i) ? s_transforms.at(i)->start_position                               : Vec2F{}; }
    Vec2F velocity(cI32 i)           { return is_valid(i) ? s_transforms.at(i)->velocity                                     : Vec2F{}; }
    Vec2F start_velocity(cI32 i)     { return is_valid(i) ? s_transforms.at(i)->start_velocity                               : Vec2F{}; }
    Vec2F move_velocity(cI32 i)      { return is_valid(i) ? s_transforms.at(i)->move_velocity                                : Vec2F{}; }
    Vec2F sum_velocity(cI32 i)       { return is_valid(i) ? s_transforms.at(i)->velocity + s_transforms.at(i)->move_velocity : Vec2F{}; }
    Vec2F acceleration(cI32 i)       { return is_valid(i) ? s_transforms.at(i)->acceleration                                 : Vec2F{}; }
    Vec2F start_acceleration(cI32 i) { return is_valid(i) ? s_transforms.at(i)->start_acceleration                           : Vec2F{}; }
    Vec2F deceleration(cI32 i)       { return is_valid(i) ? s_transforms.at(i)->deceleration                                 : Vec2F{}; }
    Vec2F start_deceleration(cI32 i) { return is_valid(i) ? s_transforms.at(i)->start_deceleration                           : Vec2F{}; }
    Vec2F max_velocity(cI32 i)       { return is_valid(i) ? s_transforms.at(i)->max_velocity                                 : Vec2F{}; }
    Vec2F start_max_velocity(cI32 i) { return is_valid(i) ? s_transforms.at(i)->start_max_velocity                           : Vec2F{}; }    

    void position(cI32 i, cVec2F p)           { if (is_valid(i)) s_transforms.at(i)->position             = p; }
    void position_x(cI32 i, cF32 x)           { if (is_valid(i)) s_transforms.at(i)->position.x           = x; }    
    void position_y(cI32 i, cF32 y)           { if (is_valid(i)) s_transforms.at(i)->position.y           = y; }
    void position_add(cI32 i, cVec2F p)       { if (is_valid(i)) s_transforms.at(i)->position            += p; }
    void position_add_x(cI32 i, cF32 x)       { if (is_valid(i)) s_transforms.at(i)->position.x          += x; }
    void position_add_y(cI32 i, cF32 y)       { if (is_valid(i)) s_transforms.at(i)->position.y          += y; }
    void start_position(cI32 i, cVec2F p)     { if (is_valid(i)) s_transforms.at(i)->start_position       = p; }
    void start_position_x(cI32 i, cF32 x)     { if (is_valid(i)) s_transforms.at(i)->start_position.x     = x; }
    void start_position_y(cI32 i, cF32 y)     { if (is_valid(i)) s_transforms.at(i)->start_position.y     = y; }
    void velocity(cI32 i, cVec2F v)           { if (is_valid(i)) s_transforms.at(i)->velocity             = v; }
    void start_velocity(cI32 i, cVec2F v)     { if (is_valid(i)) s_transforms.at(i)->start_velocity       = v; }
    void start_velocity_x(cI32 i, cF32 x)     { if (is_valid(i)) s_transforms.at(i)->start_velocity.x     = x; }
    void start_velocity_y(cI32 i, cF32 y)     { if (is_valid(i)) s_transforms.at(i)->start_velocity.y     = y; }
    void velocity_x(cI32 i, cF32 x)           { if (is_valid(i)) s_transforms.at(i)->velocity.x           = x; }
    void velocity_y(cI32 i, cF32 y)           { if (is_valid(i)) s_transforms.at(i)->velocity.y           = y; }
    void velocity_add(cI32 i, cVec2F v)       { if (is_valid(i)) s_transforms.at(i)->velocity            += v; }
    void velocity_add_x(cI32 i, cF32 x)       { if (is_valid(i)) s_transforms.at(i)->velocity.x          += x; }
    void velocity_add_y(cI32 i, cF32 y)       { if (is_valid(i)) s_transforms.at(i)->velocity.y          += y; }
    void move_velocity(cI32 i, cVec2F v)      { if (is_valid(i)) s_transforms.at(i)->move_velocity        = v; }
    void move_velocity_x(cI32 i, cF32 x)      { if (is_valid(i)) s_transforms.at(i)->move_velocity.x      = x; }
    void move_velocity_y(cI32 i, cF32 y)      { if (is_valid(i)) s_transforms.at(i)->move_velocity.y      = y; }
    void move_velocity_add(cI32 i, cVec2F v)  { if (is_valid(i)) s_transforms.at(i)->move_velocity       += v; }
    void move_velocity_add_x(cI32 i, cF32 x)  { if (is_valid(i)) s_transforms.at(i)->move_velocity.x     += x; }
    void move_velocity_add_y(cI32 i, cF32 y)  { if (is_valid(i)) s_transforms.at(i)->move_velocity.y     += y; }
    void acceleration(cI32 i, cVec2F a)       { if (is_valid(i)) s_transforms.at(i)->acceleration         = a; }
    void acceleration_x(cI32 i, cF32 x)       { if (is_valid(i)) s_transforms.at(i)->acceleration.x       = x; }
    void acceleration_y(cI32 i, cF32 y)       { if (is_valid(i)) s_transforms.at(i)->acceleration.y       = y; }
    void start_acceleration(cI32 i, cVec2F a) { if (is_valid(i)) s_transforms.at(i)->start_acceleration   = a; }
    void start_acceleration_x(cI32 i, cF32 x) { if (is_valid(i)) s_transforms.at(i)->start_acceleration.x = x; }
    void start_acceleration_y(cI32 i, cF32 y) { if (is_valid(i)) s_transforms.at(i)->start_acceleration.y = y; }
    void deceleration(cI32 i, cVec2F d)       { if (is_valid(i)) s_transforms.at(i)->deceleration         = d; }
    void deceleration_x(cI32 i, cF32 x)       { if (is_valid(i)) s_transforms.at(i)->deceleration.x       = x; }
    void deceleration_y(cI32 i, cF32 y)       { if (is_valid(i)) s_transforms.at(i)->deceleration.y       = y; }
    void start_deceleration(cI32 i, cVec2F a) { if (is_valid(i)) s_transforms.at(i)->start_deceleration   = a; }
    void start_deceleration_x(cI32 i, cF32 x) { if (is_valid(i)) s_transforms.at(i)->start_deceleration.x = x; }
    void start_deceleration_y(cI32 i, cF32 y) { if (is_valid(i)) s_transforms.at(i)->start_deceleration.y = y; }
    void max_velocity(cI32 i, cVec2F v)       { if (is_valid(i)) s_transforms.at(i)->max_velocity         = v; }
    void max_velocity_x(cI32 i, cF32 x)       { if (is_valid(i)) s_transforms.at(i)->max_velocity.x       = x; }
    void max_velocity_y(cI32 i, cF32 y)       { if (is_valid(i)) s_transforms.at(i)->max_velocity.y       = y; }
    void start_max_velocity(cI32 i, cVec2F v) { if (is_valid(i)) s_transforms.at(i)->start_max_velocity   = v; }
    void start_max_velocity_x(cI32 i, cF32 x) { if (is_valid(i)) s_transforms.at(i)->start_max_velocity.x = x; }
    void start_max_velocity_y(cI32 i, cF32 y) { if (is_valid(i)) s_transforms.at(i)->start_max_velocity.y = y; }

    bool erase(const std::size_t i) {
        if (!is_valid(i)) {
            //console::log("transform::erase ", i, " can't do it! size: ", s_transforms.size(), "\n");
            return false;
        }        
        //console::log("transform::erase ", i, "\n");
        delete s_transforms.at(i);
        s_transforms.at(i) = nullptr;
        s_unused.emplace_back(i);
        return true;        
    }
    void update() {
        for (auto& i : s_transforms) {
            if (i) i->update();
        }
    }
    void clear() {
        for (std::size_t i = 0; i < s_transforms.size(); ++i) {            
            if (s_transforms.at(i)) delete s_transforms.at(i);            
        }
        s_transforms.clear();
        s_unused.clear();
    }
}