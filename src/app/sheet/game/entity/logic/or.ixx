export module app.game.entity.logic_or;
import app.game.anim;
import app.game.entity;
import core.console;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class LogicOr : public Object {
    public:
        LogicOr() {
            m_input_limit = 2;
        }
        void update(cF32 dt) override {
            m_time_left_alive = 0;
            for (auto& i : m_inputs) {
                if (i->time_left_alive() > 0) {
                    m_time_left_alive = U16_MAX;
                    break;
                }
            }
            if (m_time_left_alive > 0) {
                m_time_left_dead = 0;
                m_current_anim = anim("idle");

                if (m_time_left_alive != U16_MAX) {
                    --m_time_left_alive;
                }
            } else {
                m_current_anim = anim("dead");
            }
            if (m_time_left_dead > 0) {
                m_time_left_alive = 0;
                if (m_time_left_dead != U16_MAX) {
                    --m_time_left_dead;
                }
            }
            sprite::rect(m_sprite, anim::source(m_current_anim));
        }
    };
}