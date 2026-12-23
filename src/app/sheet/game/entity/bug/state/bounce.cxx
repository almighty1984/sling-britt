module app.game.entity.bug;

namespace entity {
    void Bug::state_bounce(cF32 dt) {
        if (m_is_first_state_update) {
            m_is_first_state_update = false;
            m_parent = nullptr;
            sound::position(sound("bounce"), { position().x - app::config::extent().x / 2.0F,
                                               position().y - app::config::extent().y / 2.0F });
            sound::play(sound("bounce"));
            m_time_left_bouncing = 20;
        }
        
        if (m_time_left_bouncing > 0) {
            if (m_time_left_bouncing == 1) {
                sprite_scale({ 1.0F, 1.0F });
                sprite_origin(sprite_start_origin());
            } else {
                RectF body_rect = aabb_start_rect(aabb::Name::body);
                RectF bone_rect = aabb_start_rect(aabb::Name::bone);

                body_rect.h = aabb_start_rect(aabb::Name::body).h - m_time_left_bouncing / 2.0F;
                bone_rect.h = body_rect.h;
                aabb_rect(aabb::Name::body, body_rect);
                aabb_rect(aabb::Name::bone, bone_rect);
                sprite_scale(Vec2F{ 1.0F + m_time_left_bouncing / 32.0F, 1.0F - m_time_left_bouncing / 32.0F });
                sprite_origin({ sprite_start_origin().x, sprite_start_origin().y + m_time_left_bouncing / 32.0F });
            }
        }

        //console::log(class_name(), "::state_bounce() time left bouncing:, ", m_time_left_bouncing, "\n");
        if (m_time_left_bouncing == 0) {
            m_next_state = state::Type::upended;
        }
    }
}