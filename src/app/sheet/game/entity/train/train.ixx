export module app.game.entity.train;
import app.config;
import app.game.aabb;
import app.game.anim;
import app.game.camera;
import app.game.entity;
import core.console;
import core.types;
import std;

export namespace entity {
    class Train : public Object {
        F32 m_speed       = 0.0F,
            m_start_speed = 1.0F;

        Vec2F m_prev_velocity = { 0.0F, 0.0F };

        //Type m_prev_collided = Type::none;

    public:
        const char* class_name() override { return "entity::Train"; }

        //Train() {
            //m_speed = m_start_speed;
        //}
        void collide_x(cAABBInfo our, cAABBInfo other) override {
            collide_y(our, other);
        }
        void collide_y(cAABBInfo our, cAABBInfo other) override {
            if (m_time_left_colliding > 0) return;

            aabb::cName our_name = aabb::name(our.id);

            if (our_name != aabb::Name::bone) return;
            
            aabb::cName other_name = aabb::name(other.id);


            //console::log("aabb name: ", aabb::to_string(our_name), "\n");

            cVec2F our_UL = aabb::UL(our.id);
            cVec2F our_DR = aabb::DR(our.id);
            cVec2F our_center = aabb::center(our.id);
            cVec2F our_direction = direction();
            cVec2F our_velocity = velocity();

            cVec2F other_UL = aabb::UL(other.id);
            cVec2F other_DR = aabb::DR(other.id);
            cVec2F other_center = aabb::center(other.id);
            cVec2F other_direction = other.owner->direction();

            cType other_type = other.owner->type();

            if (time_left_colliding_with(other.owner) > 0) {
                return;
            }

            if (!is_track(other_type) and
                //other_type != Type::player and
                !is_trigger(other_type) and
                other_type != Type::track_trigger_UL) {
                return;
            }

            direction(other_direction);

            //console::log(class_name(), "::collide_y() ", to_string(other_type), " direction: ", other_direction.x, " ", other_direction.y, "\n");

            F32 speed = m_speed;

            //if (speed == 0.0F) {
                //velocity({});
                //return;
            //}


            /*if (std::abs(velocity().y) > std::abs(velocity().x)) {
                collide_y(our, other);
                return;
            }*/

            if (other.owner->parent()) {
                m_parent = other.owner->parent();
                //console::log(class_name(), "::collide_x() parent ", to_string(m_parent->type()), " direction: ", m_parent->direction().x, " ", m_parent->direction().y, "\n");
            }
            //direction_x(other.owner->direction().x);
            //direction_y(other.owner->direction().y);

            cF32 overlap_x = our_UL.x < other_UL.x ? our_DR.x - other_UL.x : -(other_DR.x - our_UL.x);

            if (is_track(other_type) or is_trigger(other_type)) {
                m_is_powered = other.owner->is_powered();
                m_time_left_alive = other.owner->time_left_alive();

                //direction(other_direction);

                //console::log(class_name(), "::collide_y() ", to_string(other_type), " direction: ", other_direction.x, " ", other_direction.y, "\n");
                //return;


                //if (m_time_left_alive > 0 and our_direction.x == 0.0F) {
                //    direction_x(other_direction.x);
                //}


                //if (m_is_first_update) {

                //}

                //m_speed = m_start_speed;
                // 
                //console::log("time_left_alive: ", other.owner->time_left_alive(), "\n");
                //console::log("is_powered: ", m_is_powered, "\n");
            }

            //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");


            switch (other_type) {
                case Type::track_UD: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                    position_add_x(other_UL.x - our_UL.x);

                    if (direction().y < 0.0F) {
                        velocity_y(-speed);
                    } else if (direction().y > 0.0F) {
                        velocity_y(speed);
                    }
                    break;
                }
                case Type::track_LR:
                case Type::track_trigger_UL: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                    velocity_y(0.0F);

                    if (direction().x < 0.0F) {
                        velocity_x(-speed);
                    } else if (direction().x > 0.0F) {
                        velocity_x(speed);
                    }

                    cF32 diff_y = other_center.y - our_center.y;
                    position_add_y(diff_y / 10.0F);

                    break;
                }
                case Type::track_corner_UL: {
                    //console::log(to_string(other_type), " start_direction: ", other.owner->start_direction().x, " ", other.owner->start_direction().y, "\n");
                    if (other_name == aabb::Name::up) {
                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");

                        if (direction().x > 0.0F) {
                            if (our_UL.y <= other_UL.y) {
                                velocity_x(speed);
                                velocity_y(0.0F);
                                position_add_y(other_UL.y - our_UL.y);
                            } else if (our_UL.y > other_UL.y) {
                                velocity_y(-speed);
                                //position_add_x(other_UL.x - our_UL.x);
                            }

                        } else if (direction().y > 0.0F) {
                            if (our_UL.x <= other_UL.x) {
                                position_add_x(other_UL.x - our_UL.x);
                                velocity_x(0.0F);
                                velocity_y(speed);
                            } else if (our_UL.x > other_UL.x) {
                                velocity_x(-speed);
                                velocity_y(0.0F);
                            }
                        }

                        if (our_UL.y < other_UL.y) {
                            position_add_y(other_UL.y - our_UL.y);
                        }

                        //velocity(velocity() * 0.9F);
                    } else if (other_name == aabb::Name::down) {
                        //if (our_center.y > other_DR.y) return;
                        
                        position_add_x(other_UL.x - our_UL.x);
                        velocity_x(0.0F);
                        
                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                        //time_left_colliding_with(other_type, 10);
                        if (direction().x > 0.0F) {
                            velocity_y(-speed);
                        } else if (direction().y > 0.0F) {
                            velocity_y(speed);
                        }
                    }
                    break;
                }
                case Type::track_corner_UR: {
                    if (other_name == aabb::Name::up) {
                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");

                        if (direction().y > 0.0F) {
                            if (our_DR.x > other_DR.x) {
                                velocity_x(0.0F);
                                velocity_y(speed);
                                position_add_x(other_DR.x - our_DR.x);
                            } else {
                                velocity_x(speed);
                                if (our_UL.y < other_UL.y) {
                                    position_add_y(other_DR.y - our_DR.y);
                                }
                            }
                        } else if (direction().x < 0.0F) {
                            if (our_UL.y < other_UL.y) {
                                velocity_y(0.0F);
                                position_add_y(other_DR.y - our_DR.y);
                            }
                            velocity_x(-speed);
                        }
                    } else if (other_name == aabb::Name::down) {
                        position_add_x(other_UL.x - our_UL.x);
                        //position_add_x((other_UL.x - our_UL.x) * 0.01F);
                    }
                    break;
                }
                case Type::track_corner_DL: {
                    if (other_name == aabb::Name::up) {
                        position_add_x(other_UL.x - our_UL.x);
                        velocity_x(0.0F);

                        if (direction().y < 0.0F) {
                            velocity_y(-speed);
                        } else if (direction().x > 0.0F) {
                            velocity_y(speed);
                        }
                        //time_left_colliding_with(other_type, 20);
                        //console::log(to_string(other_type), " start direction: ", other.owner->start_direction().x, " ", other.owner->start_direction().y, "\n");
                    } else if (other_name == aabb::Name::down) {
                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                        if (direction().y < 0.0F) {
                            if (our_UL.x < other_UL.x) {
                                velocity_x(0.0F);
                                velocity_y(-speed);
                            } else {
                                velocity_x(-speed);
                                if (our_UL.y > other_UL.y) {
                                    position_add_y(other_UL.y - our_UL.y);
                                }
                            }
                        } else if (direction().x > 0.0F) {
                            if (our_velocity.y > 0.0F and our_UL.y > other_UL.y) {
                                velocity_x(speed);
                                velocity_y(0.0F);
                            } else if (our_velocity.x < 0.0F) {
                                velocity_x(speed);
                                velocity_y(0.0F);
                            }
                        }

                        if (our_UL.x > other_UL.x) {
                            position_add_y(other_UL.y - our_UL.y);
                        }
                        //velocity({});
                    }
                    break;
                }
                case Type::track_corner_DR: {
                    if (other_name == aabb::Name::up) {
                        position_add_x(other_UL.x - our_UL.x);
                        velocity_x(0.0F);
                        if (direction().y < 0.0F) {
                            velocity_y(-speed);
                        }
                    } else if (other_name == aabb::Name::down) {

                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                        if (direction().x < 0.0F) {
                            if (our_velocity.y > 0.0F and our_UL.y >= other_UL.y) {
                                velocity_x(-speed);
                                velocity_y(0.0F);
                                position_add_y(other_UL.y - our_UL.y);
                            } else if (our_velocity.x > 0.0F) {
                                velocity_x(-speed);
                                velocity_y(0.0F);
                                position_add_y(other_UL.y - our_UL.y);
                            }
                        } else if (direction().y < 0.0F) {
                            if (our_DR.x >= other_DR.x) {
                                position_add_x(other_DR.x - our_DR.x);
                                velocity_x(0.0F);
                                velocity_y(-speed);
                            } else {
                                velocity_x(speed);
                                velocity_y(0.0F);
                                position_add_y((other_UL.y - our_UL.y) * 0.01F);
                            }
                        }
                    }
                    break;
                }
                case Type::track_L_1x1_0: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                    if (direction().x < 0.0F) {
                        velocity_x(speed * -0.71F);
                        velocity_y(speed * -0.71F);
                        //position_add_x(other_UL.x - our_UL.x);                        
                    } else if (direction().y > 0.0F) {
                        velocity_x(speed * 0.71F);
                        velocity_y(speed * 0.71F);

                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_L_1x1_1: {
                    if (other_name == aabb::Name::track) {
                        //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                        if (direction().y < 0.0F) {
                            velocity_x(speed * -0.71F);
                            velocity_y(speed * -0.71F);
                        } else if (direction().x > 0.0F) {
                            velocity_x(speed * 0.71F);
                            velocity_y(speed * 0.71F);
                        }
                    }
                    break;
                }
                case Type::track_R_1x1_0: {

                    if (direction().x > 0.0F) {
                        velocity_x(speed * 0.71F);
                        velocity_y(speed * -0.71F);
                    } else if (direction().y > 0.0F) {
                        velocity_x(speed * -0.71F);
                        velocity_y(speed * 0.71F);
                    }

                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_R_1x1_1: {
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);

                    //if (m_prev_collided == Type::track_R_1x1_1) return;

                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");         
                    if (our_velocity.x > 0.0F and direction().y < 0.0F) {
                        velocity_x(speed * 0.71F);
                        velocity_y(speed * -0.71F);
                    } else if (direction().y > 0.0F or direction().x < 0.0F) {
                        velocity_x(speed * -0.71F);
                        velocity_y(speed * 0.71F);
                    }                    

                    //m_prev_collided = other_type;
                    break;
                }
                case Type::track_L_2x1_0:
                case Type::track_L_2x1_1: {

                    if (direction().x < 0.0F) {                        
                        velocity_x(speed * -0.9F);
                        velocity_y(speed * -0.5F);
                    } else if (direction().x > 0.0F) {                        
                        velocity_x(speed * 0.9F);
                        velocity_y(speed * 0.5F);
                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_R_2x1_0:
                case Type::track_R_2x1_1: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                    if (direction().x < 0.0F and direction().y >= 0.0F) {
                        //if (our_UL.x < other_UL.x) {
                            //position_add_y(other_UL.y - our_UL.y);
                            velocity_x(speed * -0.9F);
                            velocity_y(speed * 0.5F);
                        //}
                    } else if (direction().x > 0.0F and direction().y <= 0.0F) {
                        //if (our_UL.x > other_UL.x) {
                            //position_add_y(other_UL.y - our_UL.y);
                            velocity_x(speed * 0.9F);
                            velocity_y(speed * -0.5F);
                        //}
                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_L_1x2_0: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");

                    if (direction().y < 0.0F) {
                        velocity_x(speed * -0.5F);
                        velocity_y(speed * -0.9F);
                    } else if (direction().y > 0.0F) {
                        velocity_x(speed * 0.5F);
                        velocity_y(speed * 0.9F);
                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_L_1x2_1: {
                    //console::log(to_string(other_type), " direction: ", direction().x, " ", direction().y, "\n");
                                        
                    if (direction().y < 0.0F) {
                        velocity_x(speed * -0.5F);
                        velocity_y(speed * -0.9F);
                    } else if (direction().y > 0.0F or direction().x > 0.0F) {
                        velocity_x(speed * 0.5F);
                        velocity_y(speed * 0.9F);
                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
                case Type::track_R_1x2_0: {
                    if (other_name == aabb::Name::track) {
                        if (direction().y <= 0.0F) {
                            velocity_x(speed * 0.5F);
                            velocity_y(speed * -0.9F);
                        } else if (direction().y > 0.0F) {
                            velocity_x(speed * -0.5F);
                            velocity_y(speed * 0.9F);
                        }
                        cVec2F diff = other_center - our_center;
                        position_add_x(diff.x * 0.01F);
                        position_add_y(diff.y * 0.01F);
                    }
                    break;
                }
                case Type::track_R_1x2_1: {
                    if (direction().y < 0.0F) {
                        velocity_x(speed * 0.5F);
                        velocity_y(speed * -0.9F);
                    } else {
                        velocity_x(speed * -0.5F);
                        velocity_y(speed * 0.9F);
                    }
                    cVec2F diff = other_center - our_center;
                    position_add_x(diff.x * 0.01F);
                    position_add_y(diff.y * 0.01F);
                    break;
                }
            }
        }
        
        void update(cF32 dt) override {
            if (m_is_first_update) {
                m_is_first_update = false;
                //m_start_speed = -1.0F;
                //velocity_x(m_start_speed);
                velocity({});
                m_prev_velocity.x = m_start_speed;

                //m_time_left_alive = 0;
                //m_time_left_dead = 0;
            }

            if (m_parent) {
                //console::log("state: ", to_string(m_parent->state()), " ", m_time_left_alive, "\n");
            }


            if (m_time_left_alive > 0) {
                //if (m_speed < 1.0F) {
                //    m_speed += 0.2F;
                //}
                //console::log(class_name(), "::update() alive\n");
                //if (m_start_speed > 0.0F and m_speed < m_start_speed) {
                //    m_speed += 0.2F;
                //} else if (m_start_speed < 0.0F and m_speed > m_start_speed) {
                //    m_speed -= 0.2F;
                //}
                //if (m_start_speed > 0.0F and m_speed > m_start_speed or
                    //m_start_speed < 0.0F and m_speed < m_start_speed) {
                    m_speed = m_start_speed;
                //}
                //if (velocity().x >= -0.05F and velocity().x <= 0.05F and
                //    velocity().y >= -0.05F and velocity().y <= 0.05F) {
                //    //console::log(class_name(), "::update() at zero\n");
                //    velocity(m_prev_velocity);
                //}
                
                //if ((velocity().y < 0.0F and direction().y > 0.0F) or
                //    (velocity().y > 0.0F and direction().y < 0.0F)) {
                //    velocity_y(direction().y);
                //}

                cVec2F sound_pos = { (position().x + sprite_rect().w / 2.0F) - app::config::extent().x / 2.0F,
                                     (position().y + sprite_rect().h / 2.0F) - app::config::extent().y / 2.0F };

                //console::log(class_name(), "::update() sound position: ", sound_pos.x, " ", sound_pos.y, "\n");
                sound_position("run", sound_pos);
                sound_is_looped("run", true);

                if (!sound_is_playing("run")) {
                    sound_play("run");
                }

                if (m_config.is_rotation_clockwise()) {
                    if (m_rotation_speed < m_config.rotation_speed_limit()) {
                        m_rotation_speed += m_config.rotation_acc();
                    }
                }
                else {
                    if (m_rotation_speed > -m_config.rotation_speed_limit()) {
                        m_rotation_speed -= m_config.rotation_acc();
                    }
                }

                //console::log("alive\n");
            } else {
                //console::log("dead\n");
                //direction({});
                //m_speed *= 0.5F;
                m_speed = 0.0F;
                //velocity(velocity() * 0.5F);

                if (m_speed > 0.0F and m_speed < 0.01F) {
                    m_speed = 0.0F;          
                } else if (m_speed < 0.0F and m_speed > -0.01F) {
                    m_speed = 0.0F;
                }
                if (sound_is_playing("run")) {
                    sound_pause("run");
                }
                
                if (m_rotation_speed < 0.0F) {
                    m_rotation_speed += m_config.rotation_dec();
                } else if (m_rotation_speed > 0.0F) {
                    m_rotation_speed -= m_config.rotation_dec();
                }

                if (m_rotation_speed >= -m_config.rotation_acc() and m_rotation_speed <= m_config.rotation_acc()) {
                    m_rotation_speed = 0.0F;
                }
            }
            
            sprite_angle_add(m_rotation_speed);
            
            m_radians = sprite_angle() * (std::numbers::pi / 180.0F);

            for (auto& i : m_aabbs) {
                if (aabb::name(i) != aabb::Name::body) continue;

                cF32 pos_x = aabb::start_rect(i).x - aabb::start_rect(i).w / 2.0F;
                cF32 pos_y = aabb::start_rect(i).y - aabb::start_rect(i).h / 2.0F;

                cF32 cos = std::cosf(m_radians);
                cF32 sin = std::sinf(m_radians);
                
                aabb::x(i, pos_x * cos - pos_y * sin + aabb::start_rect(i).w / 2.0F);
                aabb::y(i, pos_y * cos + pos_x * sin + aabb::start_rect(i).h / 2.0F);
            }

            reduce_time_left(1);
        }
    };
}