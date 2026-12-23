export module app.game.quad_tree;
import app.game.aabb;
import app.game.camera;
import core.console;
import core.types;
import core.line;
import core.sprite;
import core.transform;
import core.window;
import app.game.entity;
import app.game.trait.aabb;
import std;

struct CollisionResult {
    F32 t;        // time of impact [0,1]
    Vec2F normal;   // collision normal
};

std::optional<CollisionResult> swept_aabb_dynamic(
    cI32 a,
    cI32 b
) {
    if (!aabb::owner(a) or aabb::owner(b)) return std::nullopt;

    cF32 EPSILON = 0.001F;
    // --------------------------------------------------
    // 1. Compute relative velocity
    // Treat B as "static" and move A relative to it
    // --------------------------------------------------
    Vec2F v_rel = aabb::owner(a)->velocity() - aabb::owner(b)->velocity();

    // If both objects move together (or are nearly still),
    // no meaningful collision can be detected
    if (std::abs(v_rel.x) < EPSILON and std::abs(v_rel.y) < EPSILON)
        return std::nullopt;

    // --------------------------------------------------
    // 2. Get AABB info (axis-aligned bounding boxes)
    // --------------------------------------------------
    auto box_a = aabb::rect(a);
    auto box_b = aabb::rect(b);

    cVec2F a_position = aabb::owner(a)->position();
    cVec2F b_position = aabb::owner(b)->position();

    // Half-sizes are used to treat boxes as centered
    Vec2F half_a{ box_a.w * 0.5F, box_a.h * 0.5F };
    Vec2F half_b{ box_b.w * 0.5F, box_b.h * 0.5F };

    // Compute center positions
    Vec2F center_pos_a = a_position + half_a;
    Vec2F center_pos_b = b_position + half_b;

    // Vector from B → A
    Vec2F delta = center_pos_a - center_pos_b;

    // Expanded box (Minkowski sum)
    // This lets us treat A as a point and B as "inflated"
    Vec2F expanded{ half_a.x + half_b.x,
                    half_a.y + half_b.y };

    // --------------------------------------------------
    // 3. Compute entry/exit times per axis
    // --------------------------------------------------
    // --- X AXIS ---
    F32 t_entry_x = -std::numeric_limits<F32>::infinity(),
        t_exit_x = std::numeric_limits<F32>::infinity();

    if (std::abs(v_rel.x) < EPSILON) {
        // Moving parallel to Y axis → no X movement

        // If outside the slab → never collides
        if (std::abs(delta.x) > expanded.x)
            return std::nullopt;
    } else {
        // Compute intersection times with left/right planes            
        F32 tx1 = (-expanded.x - delta.x) / v_rel.x;
        F32 tx2 = (expanded.x - delta.x) / v_rel.x;

        t_entry_x = std::min(tx1, tx2);
        t_exit_x = std::max(tx1, tx2);
    }

    // --- Y AXIS ---
    F32 t_entry_y = -std::numeric_limits<F32>::infinity(),
        t_exit_y = std::numeric_limits<F32>::infinity();

    if (std::abs(v_rel.y) < EPSILON) {
        if (std::abs(delta.y) > expanded.y)
            return std::nullopt;
    } else {
        F32 ty1 = (-expanded.y - delta.y) / v_rel.y;
        F32 ty2 = (expanded.y - delta.y) / v_rel.y;

        t_entry_y = std::min(ty1, ty2);
        t_exit_y = std::max(ty1, ty2);
    }

    // --------------------------------------------------
    // 4. Combine axes into final time interval
    // --------------------------------------------------
    F32 t_entry = std::max(t_entry_x, t_entry_y); // latest entry
    F32 t_exit = std::min(t_exit_x, t_exit_y);  // earliest exit

    // If intervals don't overlap → no collision
    if (t_entry > t_exit)
        return std::nullopt;

    // If collision happens in the past or too far in future → ignore
    if (t_exit < 0.0F || t_entry > 1.0F)
        return std::nullopt;

    // --------------------------------------------------
    // ⭐ CORNER FIX STARTS HERE
    // --------------------------------------------------
    Vec2F normal{ 0,0 };

    F32 diff = std::abs(t_entry_x - t_entry_y);

    //console::log("diff: ", diff, "\n");

    cF32 CORNER_THRESHOLD = 5.0F;

    if (diff < CORNER_THRESHOLD) {
        console::log("corner\n");
        // 🔺 Corner hit → use diagonal normal
        normal = { (v_rel.x > 0.0F ? -1.0F : 1.0F),
                   (v_rel.y > 0.0F ? -1.0F : 1.0F) };

        // Normalize so it behaves correctly in dot products
        normal.normalize();
    } else if (t_entry_x > t_entry_y) {
        // Hit vertical face
        normal.x = (v_rel.x > 0.0F ? -1.0F : 1.0F);
    } else {
        // Hit horizontal face
        normal.y = (v_rel.y > 0.0f ? -1.0F : 1.0F);
    }

    return CollisionResult{ t_entry, normal };
}

void resolve_dynamic(cI32 a, cI32 b, float dt) {
    if (!aabb::owner(a) or aabb::owner(b)) return;

    // --------------------------------------------------
    // 1. Detect collision
    // --------------------------------------------------
    auto result = swept_aabb_dynamic(a, b);

    if (!result)
        return;

    F32 t = result->t;
    Vec2F normal = result->normal;

    // --------------------------------------------------
    // 2. Move both objects to time of impact
    // This prevents overlap (continuous collision detection)
    // --------------------------------------------------

    cVec2F a_position = aabb::owner(a)->position();
    cVec2F b_position = aabb::owner(b)->position();

    cVec2F a_velocity = aabb::owner(a)->velocity();
    cVec2F b_velocity = aabb::owner(b)->velocity();

    //aabb::owner(a)->position(a_position + a_velocity * t * dt);
    //aabb::owner(b)->position(b_position + b_velocity * t * dt);

    cAABBInfo a_info = { a, aabb::owner(a) };
    cAABBInfo b_info = { b, aabb::owner(b) };
                                  
    aabb::owner(a)->collide_y(a_info, b_info);
    aabb::owner(b)->collide_y(b_info, a_info);

    aabb::owner(a)->collide_x(a_info, b_info);
    aabb::owner(b)->collide_x(b_info, a_info);
    return;

    // --------------------------------------------------
    // 3. Compute relative velocity along normal
    // --------------------------------------------------
    Vec2F rel_vel = a_velocity - b_velocity;

    // Dot product gives how much they're moving into each other
    float vn = Vec2F::dot(rel_vel, normal);

    // If separating already → no need to resolve
    if (vn >= 0.0f)
        return;

    // --------------------------------------------------
    // 4. Apply impulse (equal mass assumption)
    // --------------------------------------------------
    // Remove velocity along the collision normal
    Vec2F impulse = normal * vn;

    auto box_a = aabb::rect(a);
    auto box_b = aabb::rect(b);
    cF32 box_a_weight_ratio = aabb::owner(a)->weight() / aabb::owner(b)->weight();
    cF32 box_b_weight_ratio = aabb::owner(b)->weight() / aabb::owner(a)->weight();

    console::log("weight: ", box_a_weight_ratio, " ", box_b_weight_ratio, "\n");

    // Split response evenly between objects
    //a.velocity(a.velocity() - impulse * 0.5F);
    //b.velocity(b.velocity() + impulse * 0.5F);
    aabb::owner(a)->velocity(a_velocity - impulse * box_b_weight_ratio * 0.5F);
    aabb::owner(b)->velocity(b_velocity + impulse * box_a_weight_ratio * 0.5F);

    // --------------------------------------------------
    // 5. Handle remaining motion (sliding)
    // --------------------------------------------------
    F32 remaining = (1.0F - t);

    // Remove normal component → keep only tangent (slide)
    Vec2F tangent_a = a_velocity - normal * Vec2F::dot(a_velocity, normal);
    Vec2F tangent_b = b_velocity - normal * Vec2F::dot(b_velocity, normal);

    // Apply remaining movement along surface
    aabb::owner(a)->position(a_position + tangent_a * remaining * dt);
    aabb::owner(b)->position(b_position + tangent_b * remaining * dt);
}


cF32 size_at_depth(cU8 d) {
    F32 size = 256.0F;
    for (U8 i = 0; i < d; ++i) {
        size /= 2.0F;
    }
    return size;
}

export class QuadTree {
    I32 m_id    = 0;
    U16 m_depth = 0;

    static inline U16 s_max_depth = 4, s_max_objects = 4;
    static inline U8  s_layer = NUM_VISIBLE_LAYERS - 1;

    static inline bool s_is_hidden = true;

    bool m_is_parent = false;

    QuadTree* m_child[4] = { nullptr };

    RectF m_rect{ 0, 0, 0, 0 };
    std::vector<I32> m_aabbs;

    I32 m_up_line    = -1,
        m_down_line  = -1,
        m_left_line  = -1,
        m_right_line = -1;

    void split() {
        cF32 half_w = m_rect.w / 2.0F, half_h = m_rect.h / 2.0F;

        m_child[0] = new QuadTree({ m_rect.x,          m_rect.y,          half_w, half_h });
        m_child[0]->m_id = m_id;

        m_child[1] = new QuadTree({ m_rect.x + half_w, m_rect.y,          half_w, half_h });
        m_child[1]->m_id = m_id + 1;

        m_child[2] = new QuadTree({ m_rect.x,          m_rect.y + half_h, half_w, half_h });
        m_child[2]->m_id = m_id + 2;

        m_child[3] = new QuadTree({ m_rect.x + half_w, m_rect.y + half_h, half_w, half_h });
        m_child[3]->m_id = m_id + 3;

        m_child[0]->m_depth = m_child[1]->m_depth = m_child[2]->m_depth = m_child[3]->m_depth = m_depth + 1;
    }
public:
    bool is_hidden() { return s_is_hidden; } void is_hidden(bool q) { s_is_hidden = q; }
    QuadTree() {

    }
    QuadTree(cRectF rect) {
        init(rect);
    }
    ~QuadTree() {
        clear();
    }
    void init(cRectF rect) {
        m_is_parent = false;
        m_rect = rect;
        if (s_is_hidden) return;
        m_up_line    = line::make({ m_rect.x, m_rect.y }, { m_rect.x + m_rect.w, m_rect.y });
        m_down_line  = line::make({ m_rect.x, m_rect.y + m_rect.h }, { m_rect.x + m_rect.w, m_rect.y + m_rect.h });
        m_left_line  = line::make({ m_rect.x, m_rect.y }, { m_rect.x,            m_rect.y + m_rect.h });
        m_right_line = line::make({ m_rect.x + m_rect.w, m_rect.y }, { m_rect.x + m_rect.w, m_rect.y + m_rect.h });
        line::layer(m_up_line,    s_layer);
        line::layer(m_down_line,  s_layer);
        line::layer(m_left_line,  s_layer);
        line::layer(m_right_line, s_layer);
        line::offset(m_up_line,    -camera::position);
        line::offset(m_down_line,  -camera::position);
        line::offset(m_left_line,  -camera::position);
        line::offset(m_right_line, -camera::position);
    }
    void max_depth(cF32 d) {
        s_max_depth = d;
    }

    cF32 x() const { return m_rect.x; }
    cF32 y() const { return m_rect.y; }
    cF32 w() const { return m_rect.w; }
    cF32 h() const { return m_rect.h; }

    std::size_t depth_at(cI32 aabb) {
        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i) {
                if (m_child[i] and
                    aabb::UL(aabb).x + camera::position.x > m_child[i]->x() and
                    aabb::DR(aabb).x + camera::position.x < m_child[i]->x() + m_child[i]->w() and
                    aabb::UL(aabb).y + camera::position.y > m_child[i]->y() and
                    aabb::DR(aabb).y + camera::position.y < m_child[i]->y() + m_child[i]->h()) {
                    return m_child[i]->depth_at(aabb);
                }
            }
        }
        return m_depth;
    }    
    std::size_t id_at(cI32 aabb) {
        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i) {
                if (m_child[i] and
                    aabb::UL(aabb).x + camera::position.x > m_child[i]->x() and
                    aabb::DR(aabb).x + camera::position.x < m_child[i]->x() + m_child[i]->w() and
                    aabb::UL(aabb).y + camera::position.y > m_child[i]->y() and
                    aabb::DR(aabb).y + camera::position.y < m_child[i]->y() + m_child[i]->h()) {
                    return m_child[i]->id_at(aabb);
                }
            }
        }
        return m_id;
    }
    std::vector<I32>& aabbs_at(cI32 aabb) {
        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i) {
                if (m_child[i] and
                    aabb::UL(aabb).x + camera::position.x > m_child[i]->x() and
                    aabb::DR(aabb).x + camera::position.x < m_child[i]->x() + m_child[i]->w() and
                    aabb::UL(aabb).y + camera::position.y > m_child[i]->y() and
                    aabb::DR(aabb).y + camera::position.y < m_child[i]->y() + m_child[i]->h()) {
                    return m_child[i]->aabbs_at(aabb);
                }
            }
        }
        return m_aabbs;
    }
    void clear() {
        line::erase(m_up_line);
        line::erase(m_down_line);
        line::erase(m_left_line);
        line::erase(m_right_line);

        m_aabbs.clear();
        m_id = 0;
        m_depth = 0;
        m_is_parent = false;
        for (int i = 0; i < 4; ++i) {
            if (m_child[i]) {
                delete m_child[i];
                m_child[i] = nullptr;
            }
        }
    }
    
    static bool is_within(cRectF boundary, cI32 aabb) {
        return aabb::UL(aabb).x + camera::position.x > boundary.x and
               aabb::DR(aabb).x + camera::position.x < boundary.x + boundary.w and
               aabb::UL(aabb).y + camera::position.y > boundary.y and
               aabb::DR(aabb).y + camera::position.y < boundary.y + boundary.h;
    }
    bool insert(cI32 aabb) {
        if (!aabb::is_active(aabb) or !is_within(m_rect, aabb)) return false;

        // Already split: try to put the object into a child.
        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i) {
                if (m_child[i]->insert(aabb)) {
                    return true;
                }
            }
            // The AABB overlaps multiple quadrants, so keep it in this node.
            if (std::find(m_aabbs.begin(), m_aabbs.end(), aabb) != m_aabbs.end()) {
                return false;
            }
            m_aabbs.emplace_back(aabb);
            return true;
        }

        // Don't insert duplicates.
        if (std::find(m_aabbs.begin(), m_aabbs.end(), aabb) != m_aabbs.end()) {
            return false;
        }
        
        m_aabbs.emplace_back(aabb);

        if (m_aabbs.size() >= s_max_objects and m_depth < s_max_depth) {
            m_is_parent = true;
            split();

            // Move existing aabbs out of this node.
            auto kept_aabbs = std::move(m_aabbs);
            m_aabbs.clear();

            // Redistribute them.
            for (const auto& kept_aabb : kept_aabbs) {
                bool is_inserted_into_child = false;

                for (std::size_t i = 0; i < 4; ++i) {
                    if (m_child[i]->insert(kept_aabb)) {
                        is_inserted_into_child = true;
                        break;
                    }
                }

                // aabb crosses a quadrant boundary.
                if (!is_inserted_into_child) {
                    m_aabbs.emplace_back(kept_aabb);
                }
            }
        }
        return true;
    }

    bool is_aabb_colliding_x(cI32 a, cI32 b) {
        if (a == b or !aabb::owner(a) or !aabb::owner(b)) return false;

        //F32 y_dec = 0.0F;
        F32 y_lessen = (aabb::DL(a).y - aabb::UL(a).y) / 16.0F;
        if      (y_lessen < 0.5F) y_lessen = 0.5F;
        else if (y_lessen > 2.0F) y_lessen = 2.0F;

        cVec2F a_vel = aabb::owner(a)->sum_velocity();
        cVec2F b_vel = aabb::owner(b)->sum_velocity();

        cVec2F vel_diff = a_vel - b_vel;

        F32 step_size = 1.0F;
        F32 largest_vel = std::max(std::abs(vel_diff.x), std::abs(vel_diff.y));
        if (largest_vel != 0.0F) {
            step_size = 1.0F / largest_vel;
        }
    
        for (F32 step = 0.0F; step < 1.0F; step += step_size) {
            if (aabb::UR(a).x + a_vel.x * step > aabb::UL(b).x + b_vel.x * step and
                aabb::UL(a).x + a_vel.x * step < aabb::UR(b).x + b_vel.x * step and
                aabb::DL(a).y + a_vel.y * step - y_lessen > aabb::UL(b).y + b_vel.y * step and
                aabb::UL(a).y + a_vel.y * step + y_lessen < aabb::DL(b).y + b_vel.y * step) {
                return true;
            }
        }
        return false;
    }
    bool is_aabb_colliding_y(cI32 a, cI32 b) {
        if (a == b or !aabb::owner(a) or !aabb::owner(b)) return false;

        //F32 x_dec = 0.0F;
        F32 x_lessen = (aabb::UR(a).x - aabb::UL(a).x) / 16.0F;
        if      (x_lessen < 0.5F) x_lessen = 0.5F;
        else if (x_lessen > 2.0F) x_lessen = 2.0F;

        Vec2F a_vel = aabb::owner(a)->sum_velocity();
        Vec2F b_vel = aabb::owner(b)->sum_velocity();

        cVec2F vel_diff = a_vel - b_vel;

        F32 step_size = 1.0F;
        F32 largest_vel = std::max(std::abs(vel_diff.x), std::abs(vel_diff.y));
        if (largest_vel != 0.0F) {
            step_size = 1.0F / largest_vel;
        }

        for (F32 step = 0.0F; step < 1.0F; step += step_size) {
            if (aabb::DL(a).y + a_vel.y * step > aabb::UL(b).y + b_vel.y * step and
                aabb::UL(a).y + a_vel.y * step < aabb::DL(b).y + b_vel.y * step and
                aabb::UR(a).x + a_vel.x * step - x_lessen > aabb::UL(b).x + b_vel.x * step and
                aabb::UL(a).x + a_vel.x * step + x_lessen < aabb::UR(b).x + b_vel.x * step) {
                return true;
            }
        }
        return false;
    }

    static bool intersects(cRectF rect, cI32 aabb) {
        if (!aabb::owner(aabb)) return false;

        Vec2F vel = aabb::owner(aabb)->sum_velocity();
        F32 step_size = 1.0F;
        F32 largest_vel = std::max(std::abs(vel.x), std::abs(vel.y));
        if (largest_vel != 0.0F) {
            step_size = 1.0F / largest_vel;
        }

        for (F32 step = 0.0F; step < 1.0F; step += step_size) {
            cVec2F UL = aabb::UL(aabb) + aabb::owner(aabb)->sum_velocity() * step + camera::position;
            cVec2F DR = aabb::DR(aabb) + aabb::owner(aabb)->sum_velocity() * step + camera::position;
            if (UL.x <= rect.x + rect.w and DR.x >= rect.x and
                UL.y <= rect.y + rect.h and DR.y >= rect.y) {
                return true;
            }
        }
        return false;
    }

    static bool intersects(cI32 aabb_a, cI32 aabb_b) {
        if (!aabb::owner(aabb_a) or !aabb::owner(aabb_b)) return false;

        Vec2F a_vel = aabb::owner(aabb_a)->sum_velocity();
        Vec2F b_vel = aabb::owner(aabb_b)->sum_velocity();

        cVec2F vel_diff = a_vel - b_vel;

        F32 step_size = 1.0F;
        F32 largest_vel = std::max(std::abs(vel_diff.x), std::abs(vel_diff.y));
        if (largest_vel != 0.0F) {
            step_size = 1.0F / largest_vel;
        }

        for (F32 step = 0.0F; step < 1.0F; step += step_size) {
            cVec2F a_UL = aabb::UL(aabb_a) + a_vel * step;
            cVec2F a_DR = aabb::DR(aabb_a) + a_vel * step;
            cVec2F b_UL = aabb::UL(aabb_b) + b_vel * step;
            cVec2F b_DR = aabb::DR(aabb_b) + b_vel * step;
            if (a_UL.x <= b_DR.x and
                a_DR.x >= b_UL.x and
                a_UL.y <= b_DR.y and
                a_DR.y >= b_UL.y) {
                return true;
            }
        }
        return false;
    }
    void query(cI32 aabb, std::vector<I32>& results) {
        if (!aabb::is_active(aabb) or !intersects(m_rect, aabb)) return;

        for (const auto& a : m_aabbs) {
            if (a != aabb and intersects(a, aabb))
                results.emplace_back(a);
        }

        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i)
                m_child[i]->query(aabb, results);
        }
    }

    void check_collisions(cF32 dt) {
        std::vector<I32> candidates;

        for (I32 aabb_a : m_aabbs) {
            candidates.clear();

            query(aabb_a, candidates);

            for (I32 aabb_b : candidates) {
                if (aabb_a == aabb_b or
                    !aabb::owner(aabb_a) or !aabb::owner(aabb_b) or
                    aabb::owner(aabb_a) == aabb::owner(aabb_b) or
                    !aabb::is_active(aabb_a) or !aabb::is_active(aabb_b)) continue;
                    
                cVec2F relative_vel = aabb::owner(aabb_a)->velocity() - aabb::owner(aabb_b)->velocity();
                    
                bool is_x_larger = std::abs(relative_vel.x) > std::abs(relative_vel.y);

                //resolve_dynamic(a, b, dt);
                    
                auto lambda_check_overlap_x = [&]() {
                    if (is_aabb_colliding_x(aabb_a, aabb_b)) {
                        cAABBInfo a_info = { aabb_a, aabb::owner(aabb_a) };
                        cAABBInfo b_info = { aabb_b, aabb::owner(aabb_b) };
                    
                        aabb::owner(aabb_a)->collide_x(a_info, b_info);
                        aabb::owner(aabb_b)->collide_x(b_info, a_info);
                    }
                };
                auto lambda_check_overlap_y = [&]() {
                    if (is_aabb_colliding_y(aabb_a, aabb_b)) {
                        cAABBInfo a_info = { aabb_a, aabb::owner(aabb_a) };
                        cAABBInfo b_info = { aabb_b, aabb::owner(aabb_b) };
                                                      
                        aabb::owner(aabb_a)->collide_y(a_info, b_info);
                        aabb::owner(aabb_b)->collide_y(b_info, a_info);
                    }
                };
                    
                if (is_x_larger) {
                    lambda_check_overlap_x();
                    lambda_check_overlap_y();
                } else {
                    lambda_check_overlap_y();
                    lambda_check_overlap_x();
                }

            }
        }

        if (m_is_parent) {
            for (std::size_t i = 0; i < 4; ++i)
                m_child[i]->check_collisions(dt);
        }
    }
};