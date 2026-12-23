export module app.game.entity.logic_not;
import app.game.anim;
import app.game.entity;
import core.console;
import core.sprite;
import core.types;
import std;

export namespace entity {
    class LogicNot : public Object {
    public:
        const char* class_name() override { return "entity::LogicNot"; }
        LogicNot() {
            m_input_limit = 1;
        }
        void update(cF32 dt) override {
            //console::log(class_name(), " start offset: ", start_offset().x, " ", start_offset().y, "\n");
            //console::log(class_name(), " is_powered: ", m_is_powered, "\n");
            for (auto& i : m_inputs) {
                m_time_left_alive = i->time_left_alive() > 0 ? 0 : U16_MAX;
                if (i->is_powered()) {
                    m_is_powered = true;
                }
            }
            /*if (m_time_left_dead > 0) {
                m_time_left_alive = 0;
                if (m_time_left_dead != U16_MAX) {
                    --m_time_left_dead;
                }
            }*/
            if (m_time_left_alive > 0) {
                m_time_left_dead = 0;
                m_current_anim = anim("idle");
                if (m_time_left_alive != U16_MAX) {
                    --m_time_left_alive;
                }
                //console::warning("alive\n");
            } else {
                //console::error("dead\n");

                m_current_anim = anim("dead");
            }
            
            sprite::rect(m_sprite, anim::source(m_current_anim));
        }
    };
}