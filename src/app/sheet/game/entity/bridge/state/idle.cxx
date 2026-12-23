module app.game.entity.bridge;
import core.console;
import core.line;
import core.rng;
import app.game.aabb;
import app.game.camera;

namespace entity {    
    void Bridge::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_time_in_state = 0;
            m_time_left_alive = U16_MAX;

            if (m_roots.size() == 2) {
                m_offset_from_L = (position_on_level().x + 16.0F - m_roots.front()->position_on_level().x);
                m_offset_from_R = (m_roots.back()->position_on_level().x + 16.0F - position_on_level().x);


                

                //if (m_offset_from_L == 0.0F) m_offset_from_L = 1.0F;

                console::log(class_name(), " from root: ", m_offset_from_L, " ", m_offset_from_R, "\n");

                cF32 min = std::min(m_offset_from_L, m_offset_from_R);

                console::log(class_name(), "::state_idle() min root distance: ", min, "\n");

                

                start_position_y(start_position().y);
                Color color_up   = { 144, 87, 87 },
                      color_down = { 144, 87, 87 };


                m_line_up_L = line::make(m_children.front()->position(), position());
                line::size(m_line_up_L, m_line_size);
                line::layer(m_line_up_L, sprite_layer() - 1);
                line::color(m_line_up_L, color_up);

                m_line_down_L = line::make(m_children.front()->position(), position());
                line::size(m_line_down_L, m_line_size);
                line::layer(m_line_down_L, sprite_layer() - 1);
                line::color(m_line_down_L, color_down);

                m_line_vertical = line::make(position() + Vec2F{ 8.0F, -16.0F + m_line_size }, position() + Vec2F{ 8.0F, 0.0F });
                line::size(m_line_vertical, m_line_size);
                line::layer(m_line_vertical, sprite_layer() - 1);
                line::color(m_line_vertical, color_up);


                if (m_is_near_wall_R) {
                    m_line_up_R = line::make(m_children.front()->position(), position());
                    line::size(m_line_up_R, m_line_size);
                    line::layer(m_line_up_R, sprite_layer() - 1);
                    line::color(m_line_up_R, color_up);

                    m_line_down_R = line::make(m_children.front()->position(), position());
                    line::size(m_line_down_R, m_line_size);
                    line::layer(m_line_down_R, sprite_layer() - 1);
                    line::color(m_line_down_R, color_down);
                }





                if (m_is_near_wall_L) {                
                    m_line_anchor_L = line::make(m_children.front()->position(), position());
                    line::size(m_line_anchor_L, m_line_size);
                    line::layer(m_line_anchor_L, sprite_layer() - 1);
                    line::color(m_line_anchor_L, color_up);
                }
                if (m_is_near_wall_R) {
                    m_line_anchor_R = line::make(m_children.back()->position(), position());
                    line::size(m_line_anchor_R, m_line_size);
                    line::layer(m_line_anchor_R, sprite_layer() - 1);
                    line::color(m_line_anchor_R, color_up);
                }
            }
        }

        if (m_roots.size() < 2) return;
        if (m_children.empty()) return;

        F32 line_up_y = -15.0F + m_line_size;
        F32 line_down_y = 2.0F;
        Vec2F line_L_start = m_children.front()->position() + Vec2F{ 8.0F, 0.0F },
              line_L_end   = position()                     + Vec2F{ 8.0F, 0.0F };
        
        if (m_children.size() == 1) {
            if (m_is_near_wall_L) {
                line_L_start = start_position() + Vec2F{  0.0F, 0.0F };
                line_L_end   = position() + Vec2F{  8.0F, 0.0F };
            }
            else if (m_is_near_wall_R) {
                line::set(m_line_up_R, position() + Vec2F{  8.0F, line_up_y },
                                       start_position() + Vec2F{ 16.0F, line_up_y });

                line::set(m_line_down_R, position() + Vec2F{  8.0F, line_down_y },
                                       start_position() + Vec2F{ 16.0F, line_down_y });
            }
        }
        
        line::set(m_line_up_L, line_L_start + Vec2F{ 0.0F,line_up_y },
                               line_L_end   + Vec2F{ 0.0F,line_up_y });

        line::set(m_line_down_L, line_L_start + Vec2F{ 0.0F,line_down_y },
                                 line_L_end   + Vec2F{ 0.0F,line_down_y });

        line::set(m_line_vertical, position() + Vec2F{ 8.0F, -15.0F + m_line_size },
                                   position() + Vec2F{ 8.0F,   0.0F });
        

        if (m_is_near_wall_L) {            
            line::set(m_line_anchor_L, start_position() + Vec2F{ -20.0F, 0.0F },
                                       start_position() + Vec2F{  -4.0F,   -15.0F + m_line_size });
        }
        else if (m_is_near_wall_R) {
            line::set(m_line_anchor_R, start_position() + Vec2F{ 20.0F, -15.0F + m_line_size },
                                       start_position() + Vec2F{ 36.0F, 0.0F });
        }
        

        F32 diff_y = (position_on_level().y) - start_position_on_level().y;
        if (diff_y < m_weight) {
            diff_y = m_weight;
        }


        F32 tension = (diff_y * diff_y);
        //if (tension > 2.0F) tension = 2.0F;
        
            for (auto& i : m_inputs) {
                m_force.y += i->force().y * 0.25F;
            }

            F32 equalize_force = (400.0F * tension / (m_offset_from_L * m_offset_from_R));

            //if (!m_inputs.empty()) {
                
            //}

            //if (m_force.y > 16.0F) {
            //    m_force.y = 16.0F;
            //    //console::log(class_name(), "::state_idle() force y: ", m_force.y, "\n");
            //}
            //if (equalize_force > m_force.y) {
            //    equalize_force = m_force.y;
            //}
            //m_force.y -= (equalize_force / 100.0F);
            //if (m_force.y < 0.0F) m_force.y = 0.0F;
            
            if (m_children.size() == 1) {
                //cF32 factor = 1.0F / 2.0F;
                cF32 factor = 1.0F / 3.0F;
                m_force.y = m_force.y * factor + m_children.back()->force().y * factor;
            }
            else if (m_children.size() == 2) {
                cF32 factor = 1.0F / 3.0F;
                m_force.y = m_force.y * factor + m_children.front()->force().y * factor + m_children.back()->force().y * factor;
            }

            
            //cF32 y = start_position_on_level().y + diff_y - camera::position.y - down_force;
            
            if (m_force.y > m_weight) {
                //m_force.y *= 0.99F;
                //m_force.y -= (equalize_force / 100.0F);
            } else {
                m_force.y = m_weight;
                //m_force.y += (equalize_force / 100.0F);
            }

            //console::log(class_name(), "::state_idle() force y: ", m_force.y, " ", equalize_force, "\n");

            position_y(start_position_on_level().y + diff_y + m_force.y - camera::position.y - equalize_force);

            //if (!m_inputs.empty()) {
            //    console::log(class_name(), "::state_idle() diff y: ", diff_y, "\n");
            //}
            
            

            //cF32 opp = start_position_on_level().y - position_on_level().y;
            //cF32 adj = std::abs(m_offset_from_L) < std::abs(m_offset_from_R) ? m_offset_from_L : m_offset_from_R;
            //cF32 tan = opp / adj;
            //m_radians = std::atanf(tan);
                
            //console::log(class_name(), "::state_idle() angle: ", angle, "\n");
        
    }

}