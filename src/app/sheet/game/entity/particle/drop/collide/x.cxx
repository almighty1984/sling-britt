module app.game.entity.particle.drop;

namespace entity {
    void ParticleDrop::collide_x(cAABBInfo our, cAABBInfo other) {
        if (other.owner == m_parent/* or m_state == state::Type::dead*/) return;

        //if (m_state == state::Type::dead or m_next_state == state::Type::dead) return;

        cVec2F our_UL = aabb::UL(our.id);
        cVec2F our_DR = aabb::DR(our.id);
        cVec2F other_UL = aabb::UL(other.id);
        cVec2F other_DR = aabb::DR(other.id);
        cVec2F our_center = aabb::center(our.id);
        cVec2F other_center = aabb::center(other.id);

        cVec2F our_velocity = velocity();
        cVec2F other_velocity = other.owner->velocity();

        cType other_type = other.owner->type();
        aabb::cName   other_name = aabb::name(other.id);

        state::cType other_state = other.owner->state();

        cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);

        cVec2F our_extent = { our_DR.x - our_UL.x, our_DR.y - our_UL.y };        
        Vec2F other_extent = { other_DR.x - other_UL.x, other_DR.y - other_UL.y };

        if (other_type == Type::level_edge) {
            velocity({});
            m_is_to_erase = true;
            return;
        }

        //if (is_ledge(other_type)) {
        //    other_extent.y = 16.0F;
        //}

        /*if (other_type == Type::clip_ledge
            and
            (our_DR.y < other_UL.y + other_size.y / 8.0F or our_UL.y > other_DR.y - other_size.y / 8.0F)) {

            collide_y(our, other);
            return;
        }*/



        switch (other_type) {
            case Type::arch_L_1x1:
            case Type::arch_R_1x1:
            case Type::arch_L_2x1_0:
            case Type::arch_L_2x1_1:
            case Type::arch_R_2x1_0:
            case Type::arch_R_2x1_1:
            case Type::slope_L_1x1:
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1:
            case Type::slope_R_1x1:
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1: {
                //collide_y(our, other);
                break;
            }
            case Type::water_line_L:
            case Type::water_line_R:
            case Type::water_line: {
                if (m_state == state::Type::wall_slide) {
                    return;
                }
                if (m_state == state::Type::dead) {
                    return;
                }
                collide_y(our, other);
                break;
            }
            case Type::clip_U:
            case Type::slope_U: {
                //collide_y(our, other);
                break;
            }            
            case Type::clip_ledge: {
                if (other_name != aabb::Name::body) return;

                if (our_center.y < other_UL.y) {
                    return;
                }
                if (our_velocity.x < 0.0F and (other_type == Type::clip_ledge_L or other_type == Type::clip_ledge_L_50) or
                    our_velocity.x > 0.0F and (other_type == Type::clip_ledge_R or other_type == Type::clip_ledge_R_50)) {
                    return;
                }
                //if (our_velocity.x < 0.0F and our_center.x < other_DR.x) {
                //    return;
                //}
                //if (our_velocity.x > 0.0F and our_center.x > other_UL.x) {                    
                //    return;
                //}
                if (m_state == state::Type::wall_slide or m_state == state::Type::ledge or m_next_state == state::Type::ledge) {
                    return;
                }
                m_time_left_until_next_state = 0;
                m_time_to_be_in_state = 10;
                m_next_state = state::Type::ledge;
                if (our_velocity.x < 0.0F and other_center.x < our_center.x) {
                    m_is_near_wall_L = true;
                    position_x(other.owner->start_offset().x + 16.0F - our_extent.x / 2.0F - camera::position.x);
                } else {                    
                    m_is_near_wall_R = true;
                    position_x(other.owner->start_offset().x - our_extent.x / 2.0F - camera::position.x);
                }
                velocity_x(0.0F);
                velocity_y(0.0F);
                m_parent = nullptr;
                
                cVec2F other_pos_on_level = other.owner->start_offset();
                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }
                break;
            }
            case Type::brick: {
                if (other.owner->is_dead()) return;

                if (other_state == state::Type::carried) {
                    position_add_x(-overlap_x);
                    velocity(other_velocity);
                    m_next_state = state::Type::dead;
                    return;
                }
                //if (our_center.y < other_UL.y) {
                //    collide_y(our, other);
                //    return;
                //}
                if (our_DR.y > other_DR.y) {
                    return;
                }

                cVec2F other_pos_on_level = other.owner->position_on_level();
                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }

                if (m_state == state::Type::wall_slide) {
                    collide_y(our, other);
                    return;
                } else if (m_state == state::Type::idle) {

                } else if (m_state == state::Type::ledge) {
                    return;
                }

                m_parent = other.owner;

                //position_add_x(-overlap_x);
                if (other_center.x < our_center.x) {
                    sprite_angle(180.0F);
                    m_is_near_wall_L = true;
                    position_x(other_DR.x - our_extent.x / 2.0F + 1.0F);

                    //sprite_is_leftward(false);
                } else {
                    sprite_angle(0.0F);
                    m_is_near_wall_R = true;
                    position_x(other_UL.x - our_extent.x / 2.0F);

                    //sprite_is_leftward(true);
                }

                velocity_x(0.0F);
                move_velocity_x(0.0F);

                m_time_in_state = 0;
                m_next_state = state::Type::ledge;
                break;
            }
            case Type::clip: 
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50:
            case Type::clip_L_50:
            case Type::clip_LU:
            case Type::clip_LD:
            case Type::clip_R_50:
            case Type::clip_RU:
            case Type::clip_RD:
            case Type::clip_L:
            case Type::clip_R:
            case Type::clip_LR: {
                if ((our_velocity.x < 0.0F and other_type == Type::clip_LU) or
                    (our_velocity.x > 0.0F and other_type == Type::clip_RU)
                    ) {
                    return;
                }

                //if (other_name == aabb::Name::down) {
                //    return;
                //}
                if (our_UL.y + our_extent.y / 2.0F > other_DR.y) return;
                if (m_state == state::Type::dead or m_state == state::Type::ledge) return;
                if (m_state == state::Type::wall_slide) {
                    collide_y(our, other);
                    return;
                }
                //if (our_velocity.x < 0.0F and (other_type == Type::clip_L or other_type == Type::clip_L_50 or other_type == Type::clip_ledge_L or other_type == Type::clip_ledge_L_50) or
                //    our_velocity.x > 0.0F and (other_type == Type::clip_R or other_type == Type::clip_R_50 or other_type == Type::clip_ledge_R or other_type == Type::clip_ledge_R_50) or
                //    our_velocity.x < 0.0F and our_velocity.y > 0.0F and other_type == Type::clip_LD or
                //    our_velocity.x > 0.0F and our_velocity.y > 0.0F and other_type == Type::clip_RD) {
                //    return;
                //}
                
                /*if ((our_DR.y < other_UL.y + other_extent.y / 8.0F or our_UL.y > other_DR.y - other_extent.y / 8.0F)) {
                    collide_y(our, other);
                    return;
                }*/

                //if (m_original_object_D_position_on_level.x == 0.0F) {
                    //console::log(class_name(), "::collide_x() ", to_string(other_type), "\n");

                    //if (is_level_geometry(other_type)) {
                    //    m_original_object_D_position_on_level.x = other.owner->start_offset().x;
                    //} else {
                    //    m_original_object_D_position_on_level.x = other_UL.x + camera::position.x;
                    //}

                    //m_original_position_on_level.x = our_UL.x + camera::position.x - overlap_x;
                //}
                /*if (our_DR.x > other_DR.x) {
                    m_is_near_wall_R = true;
                }
                if (our_UL.x < other_UL.x) {
                    m_is_near_wall_R = true;
                }*/

                cVec2F other_pos_on_level = is_level_geometry(other_type) ? other.owner->start_offset() : other_UL + camera::position;
                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }
                
                

                m_parent = nullptr;

                //position_add_x(-overlap_x);
                if (other_center.x < our_center.x) {
                    sprite_angle(180.0F);
                    m_is_near_wall_L = true;
                    position_x(other_DR.x - our_extent.x / 2.0F + 1.0F);

                    //sprite_is_leftward(false);
                } else {
                    sprite_angle(0.0F);
                    m_is_near_wall_R = true;
                    position_x(other_UL.x - our_extent.x / 2.0F);

                    //sprite_is_leftward(true);
                }

                if (m_is_near_wall_L) {

                }

                cVec2F other_pos = is_level_geometry(other_type) ? other.owner->start_offset() : other.owner->position();

                /*if (other_type == Type::clip_ledge) {
                    if (m_is_near_wall_L) {
                        position_x(other.owner->start_offset().x + 16.0F - camera::position.x);
                    } else if (m_is_near_wall_R) {
                        position_x(other.owner->start_offset().x - camera::position.x - 4.0F);
                    }
                    m_wall_drop_on_level_y = other.owner->start_offset().y + 16.0F;
                }
                else if (other_type == Type::clip_ledge_L_50) {
                    position_x(other.owner->start_offset().x - camera::position.x + 8.0F - 4.0F);                    
                    m_wall_drop_on_level_y = other.owner->start_offset().y + 16.0F;
                } else if (other_type == Type::clip_ledge_R_50) {                    
                    position_x(other.owner->start_offset().x + 6.0F - camera::position.x);
                    m_wall_drop_on_level_y = other.owner->start_offset().y + 16.0F;
                }*/

                velocity_x(0.0F);
                move_velocity_x(0.0F);

                //m_time_left_dead = rng::integer(80, 100);
                //m_time_left_dead = 100;

                m_time_in_state = 0;
                m_time_to_be_in_state = 10;
                m_next_state = state::Type::ledge;
                //m_time_left_alive = m_config.time_to_be_alive();


                /*if (m_config.weight() < 1.0F) {
                    m_time_to_be_in_state = 20;
                }
                else {
                    m_time_to_be_in_state = 1;
                }*/


                //if (is_level_geometry(other_type)) {
                //    //m_original_object_D_position_on_level.x = other.owner->start_offset().x;
                //    m_original_object_D_position_on_level = other.owner->start_offset();
                //} else {
                //    //m_original_object_D_position_on_level.x = other_UL.x + camera::position.x;
                //    m_original_object_D_position_on_level = other_UL + camera::position + other_velocity;
                //}

                F32 offset_x = 0.0F;
                /*if (m_is_near_wall_L)
                    offset_x = -4.0F;
                if (m_is_near_wall_R)
                    offset_x = 4.0F;*/

                //m_original_position_on_level.x = our_UL.x + camera::position.x - overlap_x + offset_x;
                //m_original_position_on_level.y = our_UL.y + camera::position.y;

                break;
            }
            case Type::player: {
                break;
            }
            case Type::particle_drop_blood:
            case Type::particle_drop_rain:
            case Type::particle_drop_water: {
                if (m_state == state::Type::wall_slide and other_state == state::Type::wall_slide) {
                    //collide_y(our, other);
                    
                    //position_x(other_UL.x - camera::position.x);
                    //cF32 diff_x = our_center.x - other_center.x;
                    //position_add_x(diff_x);
                    //console::log("diff_x: ", diff_x, "\n");
                    //velocity_x(diff_x * 0.5F);
                }
                break;
            }
            case Type::train_platform: {
                break;
            }
            case Type::train_saw: {
                collide_y(our, other);
                break;
            }
            default: break;
        }
    }
}