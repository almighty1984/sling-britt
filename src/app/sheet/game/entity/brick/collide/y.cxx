module app.game.entity.brick;
import app.config;
import core.console;
import app.game.aabb;
import app.game.particle_spawn;
import app.game.entity;

namespace entity {
    void Brick::collide_y(aabb::cInfo our, aabb::cInfo other) {
        if (!other.owner or is_dead() or is_carried() or other.owner->is_carried()) return;
        if (time_left_colliding_with(other.owner) > 0) return;

        if (m_parent and (m_state == state::Type::carried or m_next_state == state::Type::carried)) {
            return;
        }

        cType       other_type = other.owner->type();
        aabb::cName our_name   = aabb::name(our.id);
        
        //if ((is_slope(other_type) and other_type != Type::slope_U and our_name != aabb::Name::bone) or
        //    (!is_slope(other_type) and our_name == aabb::Name::bone)) {
        //    return;
        //}

        if ((is_arch(other_type) or is_slope(other_type)) and our_name != aabb::Name::bone) return;

        aabb::cName other_name = aabb::name(other.id);
        cVec2F other_UL        = aabb::UL(other.id);
        cVec2F other_DR        = aabb::DR(other.id);
        cVec2F other_extent    = { other_DR.x - other_UL.x, other_DR.y - other_UL.y };

        cVec2F our_UL     = aabb::UL(our.id);
        cVec2F our_DR     = aabb::DR(our.id);
        cVec2F our_extent = { our_DR.x - our_UL.x, our_DR.y - our_UL.y };


        //if (velocity().y > 0.0F and our_UL.y > other_DR.y - 4.0F) return;

        cF32 overlap_y = our_UL.y < other_UL.y ? our_DR.y - other_UL.y : -(other_DR.y - our_UL.y);

        cVec2F our_velocity = velocity() + move_velocity();
        cVec2F other_velocity = other.owner->velocity() + other.owner->move_velocity();
        //cVec2F other_move_velocity = other.owner->move_velocity();

        state::cType other_state = other.owner->state();

        bool is_to_play_bounce_sound = false;

        cVec2F sound_pos = { position().x - app::config::extent().x / 2.0F,
                             position().y - app::config::extent().y / 2.0F };

        switch (other_type) {
            case Type::arch_L_1x1:
            case Type::arch_L_2x1_0:
            case Type::arch_L_2x1_1:
            case Type::arch_R_1x1:
            case Type::arch_R_2x1_0:
            case Type::arch_R_2x1_1: {
                if (our_name != aabb::Name::bone) return;
                //if (m_parent or other.owner->parent() or is_hurting()) return;
                //console::log(class_name(), "::collide_y ", to_string(other_type), "\n");
                position_add_y(-overlap_y);
                position_add_y(2.0F);
                velocity_y(our_velocity.y * -0.9F);
                velocity_x(our_velocity.x * 0.5F);
                //if (velocity().y <= -m_break_velocity.y or velocity().y >= m_break_velocity.y) {
                hurt(other.owner);
                //return;
            //}
                break;
            }
            case Type::brick: {
                if (our_name == aabb::Name::bone or other_name == aabb::Name::bone) return;

                //if (other_state == state::Type::tossed) {
                //    hurt(other.owner);
                //    other.owner->hurt(this);
                //    velocity_y(our_velocity.y * -0.2F);
                //    other.owner->velocity_y(our_velocity.y * 0.2F);
                //    return;
                //}

                if (other_DR.y - 1.0F < our_UL.y) {
                    //m_time_left_to_clear_inputs = m_config.time_to_clear_inputs();

                    //console::log(class_name(), "::collide_y() time to clear inputs: ", m_time_left_to_clear_inputs, "\n");
                                        
                    //m_prev_num_inputs = m_inputs.size();

                    
                    //console::log(class_name(), "::collide_y() num inputs before: ", m_inputs.size(), "\n");

                    add_input(other.owner);
                    add_inputs_from(other.owner);

                    //console::log(class_name(), "::collide_y() num inputs after: ", m_inputs.size(), "\n");

                    //console::log(class_name(), "::collide_y() num inputs: ", m_inputs.size(), "\n");
                    //other.owner->velocity(velocity());
                    //console::log("add_input_from(other.owner)\n");
                    //console::log(class_name(), "::collide_y() num_inputs() ", num_inputs(), "\n");

                    //other.owner->position_add_y(-overlap_y);
                    //other.owner->is_on_ground(true);
                    //other.owner->velocity_y(0.0F);
                    //other.owner->move_velocity({});
                }
                else if (our_DR.y < other_UL.y + 2.0F) {
                    if (our_velocity.y < 0.0F) return;

                    if (our_velocity.y > 2.0F) {
                        velocity_y(-our_velocity.y * 0.5F);
                        velocity_x(our_velocity.x * 0.5F);
                        position_add_y(-overlap_y);
                        position_add_y(-1.0F);
                        m_is_on_ground = false;
                        is_to_play_bounce_sound = true;
                        console::log(class_name(), "::collide_y() brick bounce, vel: ", velocity().x, " ", velocity().y, "\n");
                    } else {
                        //console::log(class_name(), "::collide_y() brick on ground\n");
                        m_is_on_ground = true;

                        position_add_y(-overlap_y * 0.25F);

                        velocity_y(our_velocity.y * 0.5F);
                        //velocity_y(0.0F);

                        move_velocity({});


                        if (!is_interacting()) {
                            m_parent = other.owner;
                            m_original_parent_position_on_level = other_UL + camera::position;
                            //add_input(other.owner);

                            //other.owner->add_input(this);
                            //other.owner->add_inputs_from(this);
                            //console::log("other.owner->add_inputs_from(this)\n");
                            //console::log("other.owner->num_inputs() ", other.owner->num_inputs(), "\n");

                            //auto v = other.owner->inputs();
                            /*for (auto& input : m_parent->inputs()) {
                                add_input(input);
                            }*/
                        }
                    }
                    

                } else {
                    //move_velocity({});
                }
                break;
            }
            case Type::bridge: {
                if (our_name != aabb::Name::bone) return;
                
                //if (our_DR.y - 2.0F > other_UL.y) return;

                if (our_velocity.y > 2.0F) {
                    if (velocity().y > m_break_velocity.y) {
                        hurt(other.owner);
                    }
                    position_add_y(-overlap_y);
                    position_add_y(-1.0F);
                    velocity_y(our_velocity.y * -0.5F);
                    velocity_x(our_velocity.x * 0.5F);
                    //console::log(class_name(), "::collide_y() vel y: ", our_velocity.y, "\n");
                    is_to_play_bounce_sound = true;
                    other.owner->add_input(this);
                } else {
                    //console::log(class_name(), "::collide_y() on ground\n");
                    velocity_y(our_velocity.y * 0.5F);
                    //velocity_y(0.0F);
                    m_is_on_ground = true;
                    m_is_on_ground = true;
                    m_is_on_slope = true;

                    position_add_y(-overlap_y);
                }

                //velocity_x(our_velocity.x * 0.5F);

                move_velocity({});
                break;
            }
            case Type::bee:
            case Type::bee_hive: {
                if (m_state == state::Type::tossed or std::abs(our_velocity.y - other_velocity.y) >= m_break_velocity.y) {
                    collide_x(our, other);
                    return;
                }
                break;
            }
            case Type::bug: {
                if (our_DR.y > other_UL.y + other_extent.y / 2.0F) {
                    //collide_x(our, other);
                    return;
                }
                console::log("Brick::collide_y bug\n");
                //if (m_state == state::Type::tossed
                //    //std::abs(our_velocity.y - other_velocity.y) >= m_break_velocity.y
                //    ) {
                //    //velocity_y(velocity().y * -0.5F);
                //    //hurt(other.owner);
                //    //other.owner->hurt(this);
                //    collide_x(our, other);
                //    return;
                //}
                /*if (our_UL.y < other_DR.y - 2.0F) {
                    position_add_y(-overlap_y);
                    m_is_on_ground = true;
                    velocity_y(0.0F);
                    move_velocity(other_velocity);
                }*/


                position_add_y(-overlap_y);

                if (our_velocity.y > 2.0F and
                    (other_state == state::Type::upended or other_state == state::Type::bounce)) {
                    
                    console::log(class_name(), "::collide_y() bug vel: ", velocity().y, "\n");
                    max_velocity_y(10.0F);
                    velocity_y(-5.0F - velocity().y / 4.0F);
                    move_velocity_y(0.0F);                    
                    m_is_on_ground = false;
                    m_is_on_slope = false;
                    other.owner->hurt(this);
                    other.owner->next_state(state::Type::bounce);
                    return;
                }

                velocity_y(0.0F);
                move_velocity(other_velocity);
                m_is_on_ground = true;


                break;
            }
            case Type::clip:
            case Type::clip_ledge:
            case Type::clip_ledge_L:
            case Type::clip_ledge_R:
            case Type::clip_ledge_L_50:
            case Type::clip_ledge_R_50:
            case Type::clip_D:
            case Type::clip_D_50:
            case Type::clip_LD:
            case Type::clip_RD:
            case Type::clip_UD: {
                /*if (our_UL.y > other_DR.y - 2.0F) {
                    return;
                }*/
                if ((other_type == Type::clip_D or other_type == Type::clip_D_50) and velocity().y + move_velocity().y > 0.0F) {
                    return;
                }
                if (other_type == Type::clip_LD and velocity().x + move_velocity().x < 0.0F
                    and velocity().y + move_velocity().y > 0.0F) {
                    return;
                }
                if (other_type == Type::clip_RD and velocity().x + move_velocity().x > 0.0F
                    and velocity().y + move_velocity().y > 0.0F) {
                    return;
                }

                if (our_velocity.y < 0.0F and other_DR.y < our_UL.y + 2.0F) {
                    position_add_y(-overlap_y);
                    velocity_y(velocity().y * -0.5F);
                }
                if (other_UL.y > our_DR.y - 2.0F) {
                    if (our_velocity.y > 2.0F) {
                        if (velocity().y > m_break_velocity.y) {
                            hurt(other.owner);
                        }
                        position_add_y(-1.0F);
                        velocity_y(our_velocity.y * -0.5F);

                        velocity_x(our_velocity.x * 0.5F);
                        //console::log(class_name(), "::collide_y() vel y: ", our_velocity.y, "\n");
                        is_to_play_bounce_sound = true;
                    } else {
                        //console::log(class_name(), "::collide_y() on ground\n");
                        velocity_y(0.0F);
                        m_is_on_ground = true;
                    }

                    

                    move_velocity({});
                }
                break;
            }
            case Type::clip_U:
            case Type::clip_U_50:
            case Type::slope_U: {
                if (our_velocity.y < 0.0F) return;

                if (our_DR.y - 2.0F > other_UL.y) return;

                position_add_y(-overlap_y);

                if (our_velocity.y > 2.0F) {
                    if (velocity().y > m_break_velocity.y) {
                        hurt(other.owner);
                    }
                    position_add_y(-1.0F);
                    velocity_y(our_velocity.y * -0.5F);

                    velocity_x(our_velocity.x * 0.5F);
                    //console::log(class_name(), "::collide_y() vel y: ", our_velocity.y, "\n");
                    is_to_play_bounce_sound = true;
                }
                else {
                    //console::log(class_name(), "::collide_y() on ground\n");
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                }   
                    
                move_velocity({});                    
                m_is_on_slope = other_type == Type::slope_U;
                
                break;
            }
            case Type::frog: {
                if (m_state == state::Type::tossed) {
                    //if (std::abs(our_velocity.y) >= m_break_velocity.y) {
                    position_add_y(-overlap_y);
                    velocity_y(our_velocity.y * -0.5F);
                    hurt(other.owner);
                    other.owner->hurt(this);
                    return;
                }
                if (our_DR.y >= other_UL.y + 4.0F) return;

                position_add_y(-overlap_y);
                velocity_y(0.0F);
                move_velocity(other_velocity);
                m_is_on_ground = true;
                break;
            }
            case Type::particle_drop_blood:
            case Type::particle_drop_water: {
                add_child(other.owner);
                break;
            }
            case Type::player: {
                if (other_DR.y < our_UL.y + 2.0F) {
                    //m_weight = m_start_weight + other.owner->weight();
                    //console::log("player on top\n");

                    //m_prev_num_inputs = m_inputs.size();


                    //other.owner->time_left_to_clear_inputs(other.owner->config().time_to_clear_inputs());
                    add_input(other.owner);
                    //add_inputs_from(other.owner);
                    return;
                }                
                if (our_DR.y >= other_UL.y + 4.0F) return;

                position_add_y(-overlap_y);
                velocity_y(-std::abs(other_velocity.y));
                if (std::abs(our_velocity.y - other_velocity.y) >= m_break_velocity.y) {
                    //console::log(class_name(), "::collide_y() player broke brick ", other_velocity.y, "\n");
                    velocity(other_velocity);
                    hurt(other.owner);
                    //velocity_y(0.0F);

                    other.owner->velocity_x(other_velocity.x * 0.5F);
                    other.owner->velocity_y(other_velocity.y * -0.9F);
                    return;
                }
                
                
                return;

                if (other.owner->state() == state::Type::sling) {
                    velocity_x(-other.owner->rotation_speed());
                    hurt(other.owner);
                    return;
                }
                break;
            }
            case Type::slope_L_1x1: {
                //if (our_DR.y - 2.0F > other_UL.y) return;
               
                position_add_y(-overlap_y);
                
                if (!m_is_on_ground and (our_velocity.y > 2.0F or std::abs(our_velocity.x) > 2.0F)) {
                    position_add_x(-1.0F);
                    position_add_y(-1.0F);
                    if (our_velocity.y > m_break_velocity.y or our_velocity.x < -m_break_velocity.x) {
                        hurt(other.owner);
                    }
                    //velocity_y(-std::max(std::abs(our_velocity.x), std::abs(our_velocity.y)) * 0.25F);

                    if (our_velocity.x > 0.0F) {
                        position_add_y(-1.0F);
                        velocity_x(our_velocity.x * 0.5F);
                        if (our_velocity.y > 0.0F) {
                            velocity_y(-our_velocity.y * 0.5F);
                        }
                    } else if (our_velocity.x < 0.0F) {
                        position_add_y(-1.0F);
                        velocity_y(-our_velocity.y * 0.25F);
                    } else if (our_velocity.x == 0.0F) {
                        position_add_x(-1.0F);
                        velocity_x(-our_velocity.y * 0.25F);
                        velocity_y(-our_velocity.y * 0.25F);
                    }
                    if (velocity().y < -2.0F) {
                        velocity_y(-2.0F);
                    }
                    is_to_play_bounce_sound = true;
                } else {
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                    m_is_on_slope = true;
                }

                move_velocity({});
                
                break;
            }
            case Type::slope_R_1x1: {
                //if (our_DR.y - 2.0F > other_UL.y) return;
                
                position_add_y(-overlap_y);
                
                if (!m_is_on_ground and (our_velocity.y > 2.0F or std::abs(our_velocity.x) > 2.0F)) {
                    position_add_x( 1.0F);
                    position_add_y(-1.0F);
                    if (our_velocity.y > m_break_velocity.y or our_velocity.x < -m_break_velocity.x) {
                        hurt(other.owner);
                    }
                    //velocity_y(-std::max(std::abs(our_velocity.x), std::abs(our_velocity.y)) * 0.25F);

                    if (our_velocity.x < 0.0F) {
                        position_add_y(-1.0F);
                        velocity_x(our_velocity.x * 0.5F);
                        if (our_velocity.y > 0.0F) {
                            velocity_y(-our_velocity.y * 0.5F);
                        }
                    } else if (our_velocity.x > 0.0F) {
                        position_add_y(-1.0F);
                        velocity_y(-our_velocity.y * 0.25F);
                    } else if (our_velocity.x == 0.0F) {
                        position_add_x(1.0F);
                        velocity_x(our_velocity.y * 0.25F);
                        velocity_y(-our_velocity.y * 0.25F);
                    }
                    if (velocity().y < -2.0F) {
                        velocity_y(-2.0F);
                    }
                    is_to_play_bounce_sound = true;
                } else {
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                    m_is_on_slope = true;
                }

                move_velocity({});
                break;
            }
            case Type::slope_L_2x1_0:
            case Type::slope_L_2x1_1: {
                //if (our_DR.y - 2.0F > other_UL.y) return;

                position_add_y(-overlap_y);

                //console::log(class_name(), "::collide_y() vel: ", our_velocity.x, " ", our_velocity.y, "\n");
                if (!m_is_on_ground and (our_velocity.y > 2.0F or std::abs(our_velocity.x) > 2.0F)) {
                    position_add_x(-1.0F);
                    position_add_y(-1.0F);
                    if (our_velocity.y > m_break_velocity.y or our_velocity.x > m_break_velocity.x) {
                        hurt(other.owner);
                    }
                    //velocity_y(-std::max(std::abs(our_velocity.x), std::abs(our_velocity.y)) * 0.25F);
                    
                    if (our_velocity.x > 0.0F) {
                        position_add_y(-1.0F);
                        velocity_x(our_velocity.x * 0.75F);
                        if (our_velocity.y > 0.0F) {
                            velocity_y(-our_velocity.y * 0.5F);
                        }
                    }
                    else if (our_velocity.x < 0.0F) {
                        position_add_y(-1.0F);
                        velocity_y(-our_velocity.y * 0.25F);
                    }
                    else if (our_velocity.x == 0.0F) {
                        position_add_x(-1.0F);
                        velocity_x(-our_velocity.y * 0.25F);
                        velocity_y(-our_velocity.y * 0.25F);                        
                    }
                    if (velocity().y < -2.0F) {
                        velocity_y(-2.0F);
                    }                    
                    is_to_play_bounce_sound = true;
                } else {
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                    m_is_on_slope = true;
                }

                move_velocity({});
                break;
            }
            case Type::slope_R_2x1_0:
            case Type::slope_R_2x1_1: {
                //if (our_DR.y - 2.0F > other_UL.y) return;
                
                position_add_y(-overlap_y);

                if (!m_is_on_ground and (our_velocity.y > 2.0F or std::abs(our_velocity.x) > 2.0F)) {
                    position_add_x( 1.0F);
                    position_add_y(-1.0F);
                    if (our_velocity.y > m_break_velocity.y or our_velocity.x < -m_break_velocity.x) {
                        hurt(other.owner);
                    }
                    //velocity_y(-std::max(std::abs(our_velocity.x), std::abs(our_velocity.y)) * 0.25F);

                    if (our_velocity.x < 0.0F) {
                        position_add_y(-1.0F);
                        velocity_x(our_velocity.x * 0.75F);
                        if (our_velocity.y > 0.0F) {
                            velocity_y(-our_velocity.y * 0.5F);
                        }
                    } else if (our_velocity.x > 0.0F) {
                        position_add_y(-1.0F);
                        velocity_y(-our_velocity.y * 0.25F);
                    } else if (our_velocity.x == 0.0F) {
                        position_add_x(1.0F);
                        velocity_x( our_velocity.y * 0.25F);
                        velocity_y(-our_velocity.y * 0.25F);
                    }
                    if (velocity().y < -2.0F) {
                        velocity_y(-2.0F);
                    }
                    is_to_play_bounce_sound = true;
                } else {
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                    m_is_on_slope = true;
                }

                move_velocity({});
                break;
            }
            case Type::spring_U: {
                //if (m_parent) return;
                if (other_name == aabb::Name::down) {
                    position_add_y(-overlap_y);
                    velocity_y(0.0F);
                    m_is_on_ground = true;
                    return;
                }
                max_velocity_y(10.0F);
                velocity_y(-5.0F - std::abs(our_velocity.y) / 4.0F);
                //position_y(other_UL.y - our_extent.y + velocity().y - 1.0F);
                position_add_y(-overlap_y - 4.0F);
                m_is_on_ground = false;
                m_is_on_slope = false;
                break;
            }
            case Type::train_platform: {
                //console::log("hello train ", aabb::name_as_string(other_name), "\n");
                if (our_velocity.y < 0.0F or other_name == aabb::Name::bone
                    or our_DR.y > other_DR.y - 4.0F
                    //or our_DR.y - 4.0F > other_UL.y
                    ) {
                    return;
                }

                move_velocity(other_velocity);
                velocity_y(1.0F);
                position_add_y(-overlap_y / 8.0F); // move in a bit to prevent flying off
                break;
            }
            case Type::train_saw: {
                position_add_y(-overlap_y);
                cVec2F aabb_vel = aabb::velocity(other.id);
                velocity(other_velocity + aabb_vel * 0.5F - our_velocity * 0.5F);
                hurt(other.owner);
                break;
            }
            case Type::water_line_L:
            case Type::water_line_R:
            case Type::water_line: {
                if (m_state == state::Type::swim) return;

                m_next_state = state::Type::swim;
                
                bool is_to_splash = false;
                
                if (!sound_is_playing("water_enter") and !sound_is_playing("water_exit")) {
                    sound_position("water_enter", sound_pos);
                    sound_play("water_enter");
                    is_to_splash = true;
                }
                
                if (is_to_splash) {
                    console::log(class_name(), "::collide_y() velocity y: ", velocity().y, "\n");
                    cVec2F pos = Vec2F{ our_UL.x, other_UL.y } + Vec2F{ 0.0F, 0.0F };
                    cVec2F vel = Vec2F{ velocity().x * 0.9F, -std::abs(velocity().y * 0.1F) };

                    particle::splash_water(this, pos, vel, 2.0F);
                }
                break;
            }
        }
        if (is_to_play_bounce_sound) {
            m_is_on_ground = false;
            m_is_on_slope = false;
            cF32 bounce_volume = std::clamp(std::max(std::abs(our_velocity.x), std::abs(our_velocity.y)) * 4.0F, 0.0F, 100.0F);
            console::log(class_name(), "::collide_y() bounce volume: ", bounce_volume, "\n");
            sound_volume("bounce", bounce_volume);
            sound_position("bounce", sound_pos);
            sound_play("bounce");
        }
    }
}