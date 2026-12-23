export module app.game.entity.lever;
import app.game.anim;
import app.game.entity;
import app.game.aabb;
import core.console;
import core.sprite;
import core.types;

export namespace entity {
    class TriggerLever : public Object {

        void flip_it() {            
            if (m_time_left_dead == 0) {
                m_time_left_dead = U16_MAX;
                anim::source_x(anim("dead"), 0);
                anim::speed(anim("dead"), 0.5F);
            } else {
                m_time_left_dead = 0;
                anim::source_x(anim("idle"), 0);
                anim::speed(anim("idle"), 0.5F);
            }

            /*for (auto& i : m_inputs) {                
                i->time_left_dead(m_time_left_dead);
            }*/
            
        }
    public:
        const char* class_name() override { return "entity::TriggerLever"; }
        TriggerLever() {
            m_is_powered = true;
            //m_next_state = m_type == Type::trigger_lever_on ? state::Type::idle : state::Type::dead;
            //m_time_left_dead = U16_MAX;
            //m_time_left_alive = 0;
            //m_time_to_collide = 20;
            //load_config("res/entity/lever.cfg");
        }
        void state_left(cF32 dt) override;
        void state_right(cF32 dt) override;
        void state_dead(cF32 dt) override;
        void collide_x(cAABBInfo our, cAABBInfo other) override {
            if (!our.owner or !other.owner or !other.owner->parent()) return;
            //console::log("Lever collide_x ", (int)m_time_left_dead, "\n");
            cType other_type = other.owner->type();
            aabb::Name other_name = aabb::name(other.id);

            state::cType other_state = other.owner->state();
                        
            switch (other_type) {
                case Type::particle_interact: {
                    //console::log("entity::Lever::collide_x() other state: ", to_string(other_state), "\n");
                    if (other_state == state::Type::run /*and !other.owner->parent()->is_carrying()*/) {
                        //flip_it();
                    }
                    break;
                }
                default: break;
            }            
        }
        void collide_y(cAABBInfo our, cAABBInfo other) override {
            //collide_x(our, other);
        }
        void update(cF32 dt) override {
            //if (m_is_first_update) {
            //    m_is_first_update = false;
            //    m_next_state = state::Type::idle;
            //    reset_anim("idle");
            //}
            /*if (m_time_left_colliding > 0) {
                console::log("m_time_left_colliding: ", (int)m_time_left_colliding, "\n");
                --m_time_left_colliding;
            }*/
            //console::log("num outputs: ", output_objects.size(), "\n");
            if (!m_inputs.empty()) {
                //console::log(class_name(), "::update() trigger ", m_start_offset.x, " ", m_start_offset.y, " has ", m_inputs.size(), " inputs\n");

                /*if (inputs().back()->inputs.empty()) {
                    inputs().back()->add_input(std::shared_ptr<Object>(this));
                }*/
                
                //m_time_left_dead = inputs().back()->is_dead() ? -1 : 0;
                //if (m_inputs.back()->is_dead() and m_time_left_dead == 0 or
                //    !m_inputs.back()->is_dead() and m_time_left_dead > 0) {
                //    flip_it();
                //}
            }

            

            //if (m_time_left_dead > 0) {
            //    m_time_left_alive = 0;
            //    //console::log("m_time_left_dead: ", (int)m_time_left_dead, "\n");
            //    //console::log("dead\n");
            //    if (m_time_left_dead > 0) {
            //        if (m_time_left_dead != U16_MAX) {
            //            --m_time_left_dead;
            //        }
            //    }
            //    m_current_anim = anim("dead"); 
            //    //console::error("trigger dead\n");
            //} else {
            //    //console::log("alive\n");
            //    m_time_left_alive = U16_MAX;
            //    m_current_anim = anim("idle");
            //    //console::log("trigger alive\n");
            //}
            
            /*for (auto& i : output_objects) {
                i->time_left_alive(m_time_left_alive);
            }*/

            //if (anim::is_last_frame(m_current_anim)) {
            //    anim::speed(m_current_anim, 0.0F);
            //}
            //if (anim::source(m_current_anim).x ==
            //        (anim::source(m_current_anim).w * anim::texture_w(m_current_anim) / anim::source(m_current_anim).w)
            //        - anim::source(m_current_anim).w) {
            //    anim::speed(m_current_anim, 0.0F);
            //    // stop at last frame
            //}

           
            //if (m_is_first_update) {
            //    m_is_first_update = false;
            //    anim::speed(m_current_anim, 0.0F);
            //    anim::source_x(m_current_anim,
            //        (anim::source(m_current_anim).w *
            //        anim::texture_extent(m_current_anim).x / anim::source(m_current_anim).w)
            //        - anim::source(m_current_anim).w);
            //    // start at last frame
            //}
            
            state_update(dt);
            reduce_time_left(1);
            sprite::rect(m_sprite, anim::source(m_current_anim));
        }
        
    };
}