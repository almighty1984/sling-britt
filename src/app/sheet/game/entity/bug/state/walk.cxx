module app.game.entity.bug;

namespace entity {
    void Bug::state_walk(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_is_on_ground = false;

            console::log(class_name(), "::state_walk() vel: ", velocity().x, " ", velocity().y, "\n");
            m_time_in_state = 0;
            m_time_left_dead = 0;
            m_time_left_alive = U16_MAX;
            acceleration(start_acceleration());
            //deceleration(start_deceleration());
            max_velocity(start_max_velocity());

            sprite_is_hidden(false);
            sprite_is_upended(false);

            reset_anim("walk");
            
            for (auto& i : m_aabbs) {
                aabb::is_active(i, aabb::name(i) == aabb::Name::body or aabb::name(i) == aabb::Name::bone);
            }
            
            //if (m_saved_state == state::Type::upended) {                
            //    //sprite_is_leftward(!sprite_is_leftward());
            //    //console::log(class_name(), "::state_walk() new is leftward: ", sprite_is_leftward(), "\n");
            //    //console::log(class_name(), "::state_walk() sprite angle: ", sprite_angle(), "\n");
            //    //sprite_angle(0.0F);
            //}
            console::log(class_name(), "::state_walk() prev state: ", to_string(m_prev_state), "\n");

            if (m_prev_state == state::Type::carried) {
                if (sprite_angle() != 0.0F) {
                    sprite_is_leftward(!sprite_is_leftward());
                    sprite_angle(0.0F);
                }
            }
            else if (m_prev_state == state::Type::dead) {
                health_reset();
                sprite_is_leftward(rng::integer(0, 1) ? true : false);
                sprite_angle(0.0F);
            }
            m_saved_state = state::Type::walk;
        }

        set_anim("walk");

        ++m_time_in_state;
        m_parent = nullptr;
        
        //console::log(class_name(), "::state_walk() texture path: ", sprite_texture_path(), "\n");
        deceleration({});
        if (m_is_on_ground) {
            //console::log("entity::Bug walk on ground\n");
            deceleration(start_deceleration());
            move_velocity({});
            velocity({ sprite_is_leftward() ? -0.5F : 0.5F, velocity().y });



            if (m_near_object_D) {
                //console::log(class_name(), "::state_walk() near object D: ", to_string(m_near_object_D->type()), "\n");
                if (m_near_object_D->type() == Type::clip_ledge_L) {                    
                    if (velocity().x < 0.0F and position_on_level().x < m_near_object_D->start_offset().x) {
                        sprite_is_leftward(false);
                        velocity_x(-velocity().x);
                    }
                }
                else if (m_near_object_D->type() == Type::clip_ledge_R) {
                    if (velocity().x > 0.0F and position_on_level().x + aabb_rect(aabb::Name::body).w > m_near_object_D->start_offset().x + 16.0F) {
                        sprite_is_leftward(true);
                        velocity_x(-velocity().x);
                    }
                }
            }
        } else {
            //console::log("entity::Bug walk not on ground\n");
        }        
    }
}