#include "pch.h"          // doit rester en premier
#include "Launcher.h"

#include <cmath>

namespace
{
    using Snapshot = InputController::InputSnapshot;

    constexpr float kEps = 1e-5f;
    float length(cyclone::Vector3 v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }
    float rad(float deg)    { return deg * 3.14159265358979f / 180.f; }

    Snapshot keys(bool a = false, bool d = false, bool w = false, bool s = false,
                  bool q = false, bool e = false, bool k1 = false, bool k2 = false)
    {
        Snapshot sn;
        sn.key_a = a; sn.key_d = d; sn.key_w = w; sn.key_s = s;
        sn.key_q = q; sn.key_e = e; sn.key_1 = k1; sn.key_2 = k2;
        return sn;
    }
}

// NB : noms provisoires, à aligner sur la spécification L01-L05.

TEST(Launcher, L01_DefaultAimPointsTowardPlusXAndUp)
{
    Launcher l;
    const cyclone::Vector3 d = l.shotSettings().direction;
    EXPECT_GT(d.x, 0.f);
    EXPECT_GT(d.y, 0.f);
    EXPECT_NEAR(d.z, 0.f, kEps);
    EXPECT_NEAR(d.x, std::cos(rad(l.pitchDegrees())), kEps);
    EXPECT_NEAR(d.y, std::sin(rad(l.pitchDegrees())), kEps);
}

TEST(Launcher, L02_SignsOfYawAndPitch)
{
    Launcher l;
    const cyclone::Vector3 before = l.shotSettings().direction;

    l.aim(keys(false, true), 0.5f);                       // D
    EXPECT_GT(l.shotSettings().direction.z, 0.f);         // → +Z

    Launcher l2;
    l2.aim(keys(true, false), 0.5f);                      // A
    EXPECT_LT(l2.shotSettings().direction.z, 0.f);

    Launcher l3;
    l3.aim(keys(false, false, true), 0.5f);               // W
    EXPECT_GT(l3.shotSettings().direction.y, before.y);

    Launcher l4;
    l4.aim(keys(false, false, false, true), 0.5f);        // S
    EXPECT_LT(l4.shotSettings().direction.y, before.y);
}

TEST(Launcher, L02_OpposedKeysCancelOut)
{
    Launcher l;
    l.aim(keys(true, true), 1.f);                         // A + D
    EXPECT_FLOAT_EQ(l.yawDegrees(), 0.f);
}

TEST(Launcher, L03_ClampsYawPitchSpeed)
{
    Launcher l;
    l.aim(keys(false, true), 100.f);
    EXPECT_FLOAT_EQ(l.yawDegrees(), 30.f);
    l.aim(keys(true, false), 100.f);
    EXPECT_FLOAT_EQ(l.yawDegrees(), -30.f);

    l.aim(keys(false, false, true), 100.f);
    EXPECT_FLOAT_EQ(l.pitchDegrees(), 55.f);
    l.aim(keys(false, false, false, true), 100.f);
    EXPECT_FLOAT_EQ(l.pitchDegrees(), 5.f);

    l.aim(keys(false, false, false, false, false, true), 100.f);   // E
    EXPECT_FLOAT_EQ(l.speed(), 22.f);
    l.aim(keys(false, false, false, false, true, false), 100.f);   // Q
    EXPECT_FLOAT_EQ(l.speed(), 8.f);
}

TEST(Launcher, L04_DirectionNormalizedAndVelocityIsDirectionTimesSpeed)
{
    Launcher l;
    for (int i = 0; i < 20; ++i)
    {
        l.aim(keys(i % 3 == 0, i % 3 == 1, i % 2 == 0, i % 2 == 1, false, true), 0.1f);

        const ShotSettings s = l.shotSettings();
        EXPECT_NEAR(length(s.direction), 1.f, kEps);

        const cyclone::Vector3 v = s.initialVelocity();
        EXPECT_NEAR(v.x, s.direction.x * s.speed, kEps);
        EXPECT_NEAR(v.y, s.direction.y * s.speed, kEps);
        EXPECT_NEAR(v.z, s.direction.z * s.speed, kEps);
        EXPECT_NEAR(length(v), s.speed, 1e-3f);
    }
}

TEST(Launcher, L05_DeterministicAndSelectsProjectileKind)
{
    Launcher a, b;
    for (int i = 0; i < 10; ++i)
    {
        a.aim(keys(false, true, false, true), 0.05f);
        b.aim(keys(false, true, false, true), 0.05f);
    }
    const ShotSettings sa = a.shotSettings(), sb = b.shotSettings();
    EXPECT_EQ(sa.direction.x, sb.direction.x);            // exactement identiques
    EXPECT_EQ(sa.direction.y, sb.direction.y);
    EXPECT_EQ(sa.direction.z, sb.direction.z);

    EXPECT_EQ(a.shotSettings().projectileKind, ProjectileKind::Standard);
    a.aim(keys(false, false, false, false, false, false, false, true), 0.f);   // touche 2
    EXPECT_EQ(a.shotSettings().projectileKind, ProjectileKind::Heavy);
    a.aim(Snapshot{}, 0.f);                               // aucune touche : le type reste
    EXPECT_EQ(a.shotSettings().projectileKind, ProjectileKind::Heavy);
    a.aim(keys(false, false, false, false, false, false, true, false), 0.f);   // touche 1
    EXPECT_EQ(a.shotSettings().projectileKind, ProjectileKind::Standard);
}

TEST(Launcher, MouseInputDoesNotAffectAim)
{
    Launcher a, b;
    Snapshot moved;
    moved.mouse_left  = true;
    moved.mouse_delta = {120.f, -80.f};
    a.aim(moved, 1.f);
    b.aim(Snapshot{}, 1.f);
    EXPECT_EQ(a.yawDegrees(), b.yawDegrees());
    EXPECT_EQ(a.pitchDegrees(), b.pitchDegrees());
    EXPECT_EQ(a.speed(), b.speed());
}

TEST(Launcher, OriginIsPassedThroughAndNotAffectedByAiming)
{
    Launcher l;
    l.aim(keys(false, true), 0.3f);
    const cyclone::Vector3 o = l.shotSettings().origin;
    EXPECT_EQ(o.x, 1.f); EXPECT_EQ(o.y, 2.f); EXPECT_EQ(o.z, 3.f);
}