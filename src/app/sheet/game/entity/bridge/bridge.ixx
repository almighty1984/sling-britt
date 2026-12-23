export module app.game.entity.bridge;
import app.game.anim;
import app.game.aabb;
import app.game.entity;
import core.console;
import core.line;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class Bridge : public Object {
        F32 m_offset_from_L = 0.0F,
            m_offset_from_R = 0.0F;

        I32 m_line_up_L     = -1,
            m_line_up_R     = -1,
            m_line_down_L   = -1,
            m_line_down_R   = -1,
            m_line_vertical = -1,
            m_line_anchor_L = -1,
            m_line_anchor_R = -1;

        U8 m_line_size = 1;
    public:
        Bridge() {
            m_state = m_next_state = m_start_state = state::Type::idle;
        }
        ~Bridge() {
            line::erase(m_line_up_L);
            line::erase(m_line_up_R);
            line::erase(m_line_down_L);
            line::erase(m_line_down_R);
            line::erase(m_line_vertical);
            line::erase(m_line_anchor_L);
            line::erase(m_line_anchor_R);
        }
        const char* class_name() override { return "entity::Bridge"; }
        void collide_x(cAABBInfo our, cAABBInfo other) override;
        void collide_y(cAABBInfo our, cAABBInfo other) override;

        void state_idle(cF32 dt)    override;
        
        void update(cF32 dt) override {
            if (m_is_first_update) {
                m_is_first_update = false;
            }
            state_update(dt);

            reduce_time_left(1);
        }
    };
}