module app.game.entity.particle.drop;

namespace entity {
    void ParticleDrop::state_idle(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_parent = nullptr;
            m_wall_drop_on_level_y = 0.0F;
            m_inputs.clear();

            m_is_on_ground = false;
            m_is_near_wall_L = m_is_near_wall_R = false;
            m_time_in_state = 0;
            //for (auto& i : m_aabbs) {
            //    aabb::is_active(i, false);
            //}
            for (auto& i : m_aabbs) {
                aabb::is_active(i, aabb::name(i) == aabb::Name::body);
            }
            max_velocity_y(start_max_velocity().y);
            acceleration_y(start_acceleration().y);

            //if (m_type == Type::particle_drop_rain and m_prev_state != state::Type::wall_slide) {
            //    acceleration_y(0.0F);
            //}

            sprite_offset(sprite_start_offset());

            reset_anim("idle");
        }

        set_anim("idle");
        velocity_add_y(acceleration().y);


        //if (m_type == Type::particle_drop_blood) {
        //    console::log(class_name(), "::state_idle()\n");
        //}

        //++m_time_in_state;
        //if (m_time_in_state == 4) {
        //    for (auto& i : m_aabbs) {
        //        aabb::is_active(i, aabb::name(i) == aabb::Name::body);
        //    }            
        //}
        F32 radians = std::atan2f(velocity().y, velocity().x);
        if (radians < 0.0F) radians += (2 * std::numbers::pi);
        cF32 degrees = radians * (180 / std::numbers::pi);
        sprite_angle(degrees);

        if (position_on_level().x < 0.0F) {
            m_is_to_erase = true;
        }
    }
}