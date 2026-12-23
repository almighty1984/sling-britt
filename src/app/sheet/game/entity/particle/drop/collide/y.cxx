module app.game.entity.particle.drop;

#define CEILING_DROP_RANDOM_RANGE 100, 400

namespace entity {
    void ParticleDrop::collide_y(cAABBInfo our, cAABBInfo other) {
        if (other.owner == m_parent/* or m_state == state::Type::dead*/) return;
        //if (m_state == state::Type::dead or m_next_state == state::Type::dead) return;

        cType other_type = other.owner->type();

        if (other_type == Type::level_edge) {
            velocity({});
            m_is_to_erase = true;
            return;
        }

        aabb::cName   other_name = aabb::name(other.id);
        state::Type other_state = other.owner->state();

        cVec2F our_UL = aabb::UL(our.id);
        cVec2F our_DR = aabb::DR(our.id);
        cVec2F other_UL = aabb::UL(other.id);
        cVec2F other_DR = aabb::DR(other.id);

        cVec2F our_center = aabb::center(our.id);
        cVec2F other_center = aabb::center(other.id);

        cVec2F our_velocity = velocity();
        cVec2F other_velocity = other.owner->velocity();


        cVec2F our_extent = { our_DR.x - our_UL.x, our_DR.y - our_UL.y };
        cVec2F other_extent = { other_DR.x - other_UL.x, other_DR.y - other_UL.y };

        cF32 overlap_y = our_UL.y < other_UL.y ? our_DR.y - other_UL.y : -(other_DR.y - our_UL.y);

        /*if (other_type == Type::clip_L or other_type == Type::clip_R) {
            collide_x(our, other);
            return;
        }*/

        /*if (m_state == state::Type::wall_slide) {
            collide_x(our, other);
            return;
        }*/

        cVec2F other_pos_on_level =
               is_level_geometry(other_type) ? other.owner->start_offset() : other_UL + camera::position;

        const bool is_to_left = other_center.x < our_center.x;

        switch (other_type) {
            case Type::arch_L_1x1:
            case Type::arch_L_2x1_0:
            case Type::arch_L_2x1_1:
            case Type::arch_R_1x1:
            case Type::arch_R_2x1_0:
            case Type::arch_R_2x1_1: {
                if (our_velocity.y >= 0.0F) return;

                if (m_state == state::Type::wall_slide) {
                    if (camera::position.y + other_DR.y > m_wall_drop_on_level_y) {
                        m_wall_drop_on_level_y = camera::position.y + other_DR.y;
                    }
                    /*if (our_DR.y >= other_DR.y - 4.0F) {
                        position_add_y(acceleration().y);
                        m_next_state = state::Type::idle;
                    }*/
                    return;
                }

                //console::log("aabb name: ", aabb::to_string(other_name), "\n");
                //if (other_name == aabb::Name::bone or other_DR.y >= our_DR.y) return;


                if (our_DR.x < other_UL.x + other_extent.x / 8.0F or
                    our_UL.x > other_DR.x - other_extent.x / 8.0F) {
                    return;
                }

                switch (other_type) {
                    case Type::arch_L_1x1: {
                        sprite_angle(315.0F);
                        break;
                    }
                    case Type::arch_L_2x1_0:
                    case Type::arch_L_2x1_1: {
                        sprite_angle(292.5F);
                        break;
                    }
                    case Type::arch_R_1x1: {
                        sprite_angle(225.0F);
                        break;
                    }
                    case Type::arch_R_2x1_0:
                    case Type::arch_R_2x1_1: {
                        sprite_angle(247.5F);
                        break;
                    }
                }
                //console::log(class_name(), "::collide_y() weight: ", m_config.weight(), "\n");

                if (m_config.weight() < 1.0F) {
                    m_time_left_dead = rng::integer(CEILING_DROP_RANDOM_RANGE);
                }
                else {
                    m_time_left_dead = m_config.time_to_be_dead();
                }

                //position_add_y(-overlap_y);

                position_y(other_DR.y - 6.0F);
                sprite_offset_y(0.0F);
                velocity_x(0.0F);
                velocity_y(0.0F);
                m_next_state = state::Type::dead;
                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }
                break;
            }
            case Type::clip_ledge:
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50: {
                if (other_name != aabb::Name::body) return;

                //if (m_state == state::Type::wall_slide) return;
                if (our_center.y >= other_UL.y or our_velocity.y < 0.0F) {
                    return;
                }
                if (other_type == Type::clip_ledge_L) {
                    if (our_center.x < other_UL.x) {
                        return;
                    }
                } else if (other_type == Type::clip_ledge_R) {
                    if (our_center.x > other_DR.x) {
                        return;
                    }
                }

                if (our_UL.x < other_UL.x) {
                    position_x(other_UL.x);
                }
                else if (our_DR.x > other_DR.x) {
                    position_x(other_UL.x - our_extent.x);
                }


                position_add_y(-overlap_y);                
                velocity_y(0.0F);
                move_velocity_y(0.0F);
                velocity_x(0.0F);
                //m_parent = nullptr;
                m_is_on_ground = true;
                //sprite_offset_y(-6.0F);
                m_next_state = state::Type::dead;
                break;
            }
            case Type::clip_L:
            case Type::clip_L_50:
            case Type::clip_R:
            case Type::clip_R_50:
            case Type::clip_LR: {
                if ((other_type == Type::clip_L and our_DR.x > other_DR.x) or
                    (other_type == Type::clip_R and our_UL.x < other_UL.x)) {
                    m_is_to_erase = true;
                    return;
                }
                if (m_state == state::Type::wall_slide) {
                    if (other.owner->start_offset().y + 16.0F > m_wall_drop_on_level_y) {
                        m_wall_drop_on_level_y = other.owner->start_offset().y + 16.0F;
                    }
                    return;
                }

                //if (our_center.y > other_UL.y) {
                    //collide_x(our, other);
                //}
                break;
            }
            case Type::brick: {
                if (other.owner->is_dead()) return;

                if (other_state == state::Type::carried) {
                    position_add_y(-overlap_y);
                    velocity(other_velocity);
                    m_next_state = state::Type::dead;
                    return;
                }
                //if (our_velocity.y < 0.0F) return;
                //if (our_center.y > other_DR.y) return;

                if (our_center.x < other_UL.x or our_center.x > other_DR.x) {                    
                    //m_next_state = state::Type::wall_slide;
                    return;
                }

                if (our_DR.x < other_UL.x + other_extent.x / 8.0F or
                    our_UL.x > other_DR.x - other_extent.x / 8.0F) {
                    return;
                }
                //if (our_center.y > other_UL.y) return;

                if (m_state == state::Type::wall_slide) {
                    if (our_center.x - 2.0F < other_UL.x or our_center.x + 2.0F > other_DR.x) {
                        return;
                    }
                }
                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }
                m_parent = other.owner;                
                
                if (m_type == Type::particle_drop_blood) {
                    cF32 diff_x = m_is_near_wall_L ? std::abs(our_center.x - other_DR.x) : std::abs(our_center.x - other_UL.x);
                    if (diff_x <= 3.0F) {
                        return;
                    }
                }
                m_original_parent_position_on_level = other_UL + camera::position;
                m_next_state = state::Type::dead;

                if (m_state == state::Type::wall_slide) {
                    if (m_is_near_wall_L) {
                        cF32 diff_x = other_DR.x - our_center.x;
                        position_add_x(diff_x / 10.0F);
                    } else if (m_is_near_wall_R) {
                        cF32 diff_x = other_UL.x - our_center.x;
                        position_add_x(diff_x / 10.0F);
                    }                    
                } else {
                    if (our_center.x < other_UL.x) {
                        position_x(other_UL.x);                        
                    }
                    else if (our_center.x > other_DR.x) {
                        position_x(other_DR.x - our_extent.x);                        
                    }
                }
                //position_add_y(-overlap_y);
                position_y(other_UL.y - our_extent.y);
                velocity_y(0.0F);
                velocity_x(0.0F);
                move_velocity_y(0.0F);
                m_is_on_ground = true;
                break;
            }
            case Type::bridge: {
                if (m_state == state::Type::dead
                    or our_UL.y > other_UL.y or our_velocity.y < 0.0F or
                    our_DR.x - 2.0F < other_UL.x or
                    our_UL.x + 2.0F > other_DR.x) return;

                position_add_y(-overlap_y);
                m_original_position_on_level = other_UL;
                velocity({});                
                m_is_on_ground = true;
                m_is_near_wall_L = m_is_near_wall_R = false;
                m_next_state = state::Type::dead;                
                m_parent = other.owner;
                sprite_angle(270.0F);
                break;
            }
            case Type::clip:            
            case Type::clip_UD:
            case Type::clip_LD:
            case Type::clip_RD:
            case Type::clip_D:
            case Type::clip_D_50:            
            case Type::clip_U:
            case Type::clip_U_50:
            case Type::clip_LU:
            case Type::clip_RU:
            case Type::slope_U:
            case Type::train_platform: {                
                //if (m_state == state::Type::wall_slide) {
                //    if (other_type == Type::clip_U or other_type == Type::slope_U) {
                //        m_next_state = state::Type::dead;
                //        position_add_y(-overlap_y);
                //        velocity_y(0.0F);
                //        //m_wall_drop_on_level_y = 0.0F;
                //        //m_original_parent_position_on_level = {};
                //        //m_parent = nullptr;
                //        return;
                //    }
                //}
                if (time_left_colliding_with(other.owner) > 0) return;

                if (other_type == Type::train_platform) {
                    if (other_name != aabb::Name::body) {
                        return;
                    }
                    if (our_velocity.y < 0.0F or
                        our_center.y > other_UL.y or
                        our_center.x < other_UL.x or
                        our_center.x > other_DR.x) {
                        return;
                    }
                }
                if (our_velocity.y < 0.0F and
                    (other_type == Type::clip_U or
                        other_type == Type::slope_U)) {
                    return;
                }
                if (our_velocity.y > 0.0F and
                    (other_type == Type::clip_LD or
                        other_type == Type::clip_RD or
                        other_type == Type::clip_D or
                        other_type == Type::clip_D_50)) {
                    return;
                }

                if (our_velocity.y > 0.0F and (other_type == Type::clip_D or
                                               other_type == Type::clip_D_50 or
                                               other_type == Type::clip_LD or
                                               other_type == Type::clip_RD)) {
                    return;
                }
                //if (m_state == state::Type::dead or m_state == state::Type::ledge) return;

                if (other_pos_on_level.y + other_extent.y > m_wall_drop_on_level_y) {
                    m_wall_drop_on_level_y = other_pos_on_level.y + other_extent.y;
                }

                //m_parent = other.owner;
                

                
                /*if (our_DR.x < other_UL.x + other_extent.x / 8.0F or
                    our_UL.x > other_DR.x - other_extent.x / 8.0F) {
                    return;
                }*/
                if (our_velocity.y < 0.0F and
                    other_DR.y < our_UL.y + our_extent.y / 2.0F and
                    other_type != Type::clip_U    and
                    other_type != Type::clip_U_50 and
                    other_type != Type::clip_L    and
                    other_type != Type::clip_L_50 and
                    other_type != Type::clip_R    and
                    other_type != Type::clip_R_50 and
                    other_type != Type::slope_U
                    ) {

                    //if (our_center.y > other_DR.y) {
                    //    return;
                    //}

                    //position_add_y(-overlap_y);
                    position_y(other_DR.y - 4.0F);

                    velocity_y(0.0F);
                    velocity_x(0.0F);
                    

                    m_next_state = state::Type::dead;

                    m_parent = nullptr;
                    m_is_on_ground = false;
                    
                    //console::log(class_name(), "::collide_y() weight: ", m_config.weight(), "\n");

                    if (m_config.weight() < 1.0F) {
                        m_time_left_dead = rng::integer(CEILING_DROP_RANDOM_RANGE);
                    }
                    sprite_angle(270.0F);


                    //console::log(class_name(), "::collide_y() ceiling: ", to_string(other_type), "\n");
                    //console::log("time left dead: ", m_time_left_dead, "\n");
                }
                else if (our_velocity.y > 0.0F and
                           other_UL.y > our_UL.y + our_extent.y / 4.0F and
                           other_type != Type::clip_LD and
                           other_type != Type::clip_RD and
                           other_type != Type::clip_D  and
                           other_type != Type::clip_D_50) {

                    

                    m_parent = other.owner;
                    //m_original_parent_position_on_level.y = other_pos_on_level.y;
                    //m_original_parent_position_on_level = other_pos_on_level;
                    if (is_level_geometry(other_type)) {
                        if (m_state == state::Type::idle) {
                            
                        }

                        if (other_type != Type::clip_L and other_type != Type::clip_L_50 and
                            other_type != Type::clip_R and other_type != Type::clip_R_50 and
                            other_type != Type::clip_LR) {
                            m_next_state = state::Type::dead;
                        }
                        
                        //m_original_position_on_level = {};
                        //m_original_parent_position_on_level = {};
                        //m_original_position_on_level.y = our_UL.y + camera::position.y;
                        //m_original_position_on_level.x = our_UL.x + camera::position.x;
                    } else {
                        cF32 diff_x = m_is_near_wall_L ? std::abs(our_center.x - other_DR.x) : std::abs(our_center.x - other_UL.x);
                        if (other_type == Type::brick) {
                            //console::log(class_name(), "::collide_y() diff_x: ", diff_x, "\n");
                            if (diff_x <= 3.0F) {
                                return;
                            }
                        }
                        m_original_parent_position_on_level = other_UL + camera::position;
                        m_next_state = state::Type::dead;
                    }

                    if (m_state == state::Type::wall_slide) {
                        if (m_is_near_wall_L) {
                            cF32 diff_x = other_DR.x - our_center.x;
                            position_add_x(diff_x / 10.0F);
                        }
                        else if (m_is_near_wall_R) {
                            cF32 diff_x = other_UL.x - our_center.x;
                            position_add_x(diff_x / 10.0F);
                        }
                        //console::log(class_name(), "::collide_y() ", to_string(other_type), "\n");

                        m_time_left_alive = m_config.time_to_be_alive();
                        m_time_in_state = 0;
                        //if (our_velocity.x == 0.0F) {
                            if (other_type == Type::clip_L or other_type == Type::clip_L_50 or
                                other_type == Type::clip_R or other_type == Type::clip_R_50 or
                                other_type == Type::clip_LR) {                                
                                return;
                            }
                        //}
                    }
                    
                    position_add_y(-overlap_y);
                    //position_add_y(2.0F);

                    
                    //if (!m_is_near_wall_L and !m_is_near_wall_R) {
                        velocity_y(0.0F);
                    //}
                        move_velocity_y(0.0F);

                    velocity_x(0.0F);

                    //m_parent = nullptr;

                    m_is_on_ground = true;

                    //sprite_offset_y(-6.0F);

                }
                break;
            }
            case Type::slope_L_1x1:
            case Type::slope_R_1x1:
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1:
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1: {
                if (m_is_on_ground) return;
                if (our_velocity.y < 0.0F) return;
                //if (our_DR.y < other_UL.y) return;
                //cF32 diff_x = our_center.x - other_center.x;
                //console::log("diff x: ", diff_x, "\n");

                //console::log(to_string(other_type), " y: ", aabb::start_rect(other.id).y, "\n");

                switch (other_type) {
                    case Type::slope_L_1x1:   sprite_angle( 45.0F); break;
                    case Type::slope_R_1x1:   sprite_angle(135.0F); break;
                    case Type::slope_L_2x1_0: sprite_angle( 67.5F); break;
                    case Type::slope_L_2x1_1: sprite_angle( 67.5F); break;
                    case Type::slope_R_2x1_0: sprite_angle(112.5F); break;
                    case Type::slope_R_2x1_1: sprite_angle(112.5F); break;
                }
                //position_add_y(-overlap_y);
                cF32 w = aabb::start_rect(other.id).w;
                cF32 h = aabb::start_rect(other.id).h;
                
                position_x(other.owner->start_offset().x + aabb::start_rect(other.id).x - w / 2.0F - camera::position.x);
                position_y(other.owner->start_offset().y + aabb::start_rect(other.id).y - h - camera::position.y - sprite_offset().y);

                //console::log("overlap y: ", overlap_y, "\n");
                //position_add_y(4.0F);
                //position_y(other_UL.y - 8.0F);

                //position_x(other_UL.x);

                //cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);
                //position_add_x(-overlap_x);

                //console::log(aabb::start_rect(our.id).y, "\n");

                

                velocity_y(0.0F);
                acceleration_y(0.0F);

                velocity_x(0.0F);

                if (m_state != state::Type::dead) {
                    m_next_state = state::Type::dead;
                    m_time_left_dead = m_config.time_to_be_dead();
                }
                m_parent = nullptr;

                m_is_near_wall_L = m_is_near_wall_R = false;
                m_is_on_ground = true;
                m_is_on_slope = true;
                break;
            }
            case Type::particle_drop_blood:
            case Type::particle_drop_rain:
            case Type::particle_drop_water: {
                if (m_state == state::Type::wall_slide and other_state == state::Type::wall_slide) {
                    add_input(other.owner);

                    //cF32 diff_x = other_center.x - our_center.x;
                    //position_add_x(diff_x / 10.0F);
                }
                break;
            }
            case Type::spring_U: {
                if (m_state == state::Type::dead) return;

                //if (our_velocity.y < 0.0F) return;

                if (other_name == aabb::Name::down) {
                    if (our_DR.x < other_UL.x + 4.0F or
                        our_UL.x > other_DR.x - 4.0F) {
                        return;
                    }
                    //position_y(other_UL.y - 8.0F);
                    position_add_y(-overlap_y - 4.0F);
                    velocity({});
                    m_is_on_ground = true;
                    m_is_near_wall_L = m_is_near_wall_R = false;
                    m_next_state = state::Type::dead;
                    m_parent = other.owner;
                }
                break;
            }
            case Type::water_line_L:
            case Type::water_line_R:
            case Type::water_line: {
                if (m_state == state::Type::dead) return;
                position_add_y(-overlap_y);
                m_original_position_on_level = other_UL;
                velocity({});
                //move_velocity() = other.owner->velocity();
                m_is_on_ground = true;
                m_is_near_wall_L = m_is_near_wall_R = false;
                m_next_state = state::Type::dead;
                //m_time_left_dead = m_config.time_to_be_dead();

                m_parent = other.owner;

                sprite_angle(270.0F);
                break;
            }
            //case Type::train_platform: {
            //    if (other_name != aabb::Name::body or
            //        our_DR.y < other_UL.y + 4.0F) {
            //        return;
            //    }
            //    m_parent = other.owner;
            //    position_y(other_UL.y - our_extent.y);
            //    velocity({});
            //    move_velocity() = other.owner->velocity();
            //    m_is_on_ground = true;
            //    m_is_near_wall_L = m_is_near_wall_R = false;
            //    m_next_state = state::Type::dead;
            //    sprite_angle(270.0F);
            //
            //    m_original_parent_position_on_level = other_UL + camera::position;
            //    break;
            //}
            case Type::train_saw: {
                if (m_state != state::Type::idle) return;        

                m_parent = other.owner;
                m_parent_aabb = other.id;
                m_next_state = m_type == Type::particle_drop_blood ? state::Type::sling : state::Type::dead;
                m_is_on_ground = false;
                velocity({});
                if (m_config.weight() < 1.0F) {
                    m_time_to_be_in_state = rng::integer(CEILING_DROP_RANDOM_RANGE);
                }
                break;
            }
            default: break;
        }
    }
}