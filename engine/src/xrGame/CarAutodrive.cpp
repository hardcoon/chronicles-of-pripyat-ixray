#include "StdAfx.h"
#include "Car.h"
#include "Level.h"

// COP_ENGINE_PATCH: COP-ENG-295 - scoped control of one vacant single-player car.
bool CCar::AutodriveAvailable()
{
    return IsGameTypeSingle() && !Owner() && !getDestroy() && !CPHDestroyable::Destroyed() &&
        g_Alive() && m_pPhysicsShell && !m_driving_wheels.empty() && !m_steering_wheels.empty() &&
        !m_breaking_wheels.empty() && !GetScriptControl() && !m_travel_job;
}

u32 CCar::AutodriveBegin()
{
    if (m_autodriver || !AutodriveAvailable() || b_engine_on || m_fuel <= EPS ||
        CurrentVel().square_magnitude() > .5f*.5f || XFORM().j.y < .75f)
        return 0;

    StartEngine();
    if (!b_engine_on)
        return 0;

    static u32 next_token = 0;
    if (++next_token == 0)
        ++next_token;
    m_autodriver = next_token;
    m_autodrive_at = Device.dwTimeGlobal;
    m_autodrive_overdue_updates = 0;
    m_autodrive_started_at = AutodriveDoorsClosed() ? 0 : m_autodrive_at;
    m_autodrive_speed = 0.f;
    m_autodrive_steer = 0.f;
    ResetKeys();
    SteerIdle();
    HandBreak();
    CloseAutodriveDoors();
    // COP_ENGINE_PATCH: COP-ENG-296 - use the car's ordinary headlight circuit.
    if (!m_lights.IsOn())
    {
        m_lights.TurnOnHeadLights();
        m_autodrive_owns_headlights = m_lights.IsOn();
    }
    processing_activate();
    return m_autodriver;
}

// COP_ENGINE_PATCH: COP-ENG-297 - drive away with the actual panels closed.
void CCar::CloseAutodriveDoors()
{
    const auto close = [](CCarDoor& door)
    {
        if (door.state == CCarDoor::opened || door.state == CCarDoor::opening)
            door.Close();
    };
    for (auto& [bone, door] : m_doors)
    {
        const auto group = m_linked_door_groups.find(bone);
        if (group == m_linked_door_groups.end())
            close(door);
        else if (group->second.front() == bone)
            for (auto part = group->second.rbegin(); part != group->second.rend(); ++part)
                close(m_doors.at(*part));
    }
}

bool CCar::AutodriveDoorsClosed() const
{
    return std::all_of(m_doors.begin(), m_doors.end(), [](const auto& entry)
    {
        const auto state = entry.second.state;
        return state == CCarDoor::closed || state == CCarDoor::broken;
    });
}

int CCar::PrepareAutodriveDoors()
{
    if (!AutodriveAvailable() || HasAutodriver() || b_engine_on || CurrentVel().square_magnitude() > .5f*.5f)
        return -1;
    if (AutodriveDoorsClosed())
        return 1;
    // Plan using the true width of the car after the hinges settle.
    CloseAutodriveDoors();
    m_pPhysicsShell->Enable();
    return 0;
}

bool CCar::ToggleParkedPanel()
{
    if (!IsGameTypeSingle() || Owner() || HasAutodriver() || getDestroy() ||
        CPHDestroyable::Destroyed() || !g_Alive() || !m_pPhysicsShell ||
        CurrentVel().square_magnitude() > .5f*.5f)
        return false;

    u16 selected = BI_NONE;
    int count = 0;
    for (const auto& [bone, door] : m_doors)
    {
        if (!door.Joint || !door.Joint->bActive || door.state == CCarDoor::broken)
            continue;
        const auto group = m_linked_door_groups.find(bone);
        if (group != m_linked_door_groups.end() && group->second.front() != bone)
            continue;
        if (Random.randI(++count) == 0)
            selected = bone;
    }
    if (selected == BI_NONE)
        return false;
    m_pPhysicsShell->Enable();
    return DoorUse(selected);
}

int CCar::DoorState(u16 id) const
{
    const u16 bone = resolve_door_bone(id);
    return bone == BI_NONE ? -1 : int(m_doors.at(bone).state);
}

bool CCar::AutodriveInput(u32 token, float speed, float steer)
{
    if (!m_autodriver || token != m_autodriver || !_valid(speed) || !_valid(steer))
        return false;
    const float elapsed = _min(.2f, (Device.dwTimeGlobal - m_autodrive_at) * .001f);
    m_autodrive_at = Device.dwTimeGlobal;
    m_autodrive_overdue_updates = 0;
    m_autodrive_speed = clampr(speed, -3.2f, 5.f);
    m_autodrive_steer = clampr(steer, -1.f, 1.f);

    // COP_ENGINE_PATCH: COP-ENG-301 - Anomaly Donation Bridge BTR speed control.
    // Apply assistance only on validated commands from the owner of this vacant car.
    if (!AutodriveAvailable() || !b_engine_on || b_starting || m_dcp_drive_pending ||
        m_autodrive_started_at || XFORM().j.y < .75f || elapsed <= 0.f)
        return true;

    Fvector velocity = CurrentVel();
    const Fvector& heading = XFORM().k;
    const float length = _sqrt(heading.x * heading.x + heading.z * heading.z);
    if (length < .5f)
        return true;

    const float forward_x = heading.x / length;
    const float forward_z = heading.z / length;
    const float along = velocity.x * forward_x + velocity.z * forward_z;
    const bool stopping = _abs(m_autodrive_speed) < .05f || along * m_autodrive_speed < -.4f;
    if (!stopping && (e_state_drive != drive ||
        (CurrentTransmission() == 0) != (m_autodrive_speed < 0.f)))
        return true;

    Fvector ground = Position();
    ground.y += TravelBounds().min.y + .30f;
    const Fvector downward = {0.f, -1.f, 0.f};
    collide::rq_result hit;
    if (!Level().ObjectSpace.RayPick(ground, downward, .85f, collide::rqtStatic, hit, this))
        return true;

    if (stopping)
    {
        const float horizontal = _sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
        if (horizontal < .02f)
            return true;
        const float factor = _max(0.f, 1.f - 12.f * elapsed / horizontal);
        velocity.x *= factor;
        velocity.z *= factor;
    }
    else
    {
        // Keep the native gearbox, tyre steering, vertical and lateral motion.
        const float uphill = _max(0.f, heading.y * (m_autodrive_speed < 0.f ? -1.f : 1.f));
        const float limit = (5.5f + 9.81f * uphill) * elapsed;
        const float correction = clampr(m_autodrive_speed - along, -limit, limit);
        if (_abs(correction) < .02f)
            return true;
        velocity.x += forward_x * correction;
        velocity.z += forward_z * correction;
    }
    m_pPhysicsShell->Enable();
    m_pPhysicsShell->set_LinearVel(velocity);
    return true;
}

void CCar::AutodriveStop(u32 token)
{
    if (token && token == m_autodriver)
        EndAutodrive();
}

void CCar::EndAutodrive(bool hand_over)
{
    if (!m_autodriver)
        return;

    m_autodriver = 0;
    m_autodrive_started_at = 0;
    m_autodrive_speed = 0.f;
    m_autodrive_steer = 0.f;
    m_steering_limit_factor = 1.f;
    ResetKeys();
    if (!hand_over)
    {
        StopEngine();
        if (m_autodrive_owns_headlights)
            m_lights.TurnOffHeadLights();
    }
    m_autodrive_owns_headlights = false;
    if (m_pPhysicsShell && !CPHDestroyable::Destroyed())
    {
        Unclutch();
        NeutralDrive();
        SteerIdle();
        HandBreak();
    }
    processing_deactivate();
}

void CCar::UpdateAutodrive()
{
    if (!m_autodriver)
        return;
    // COP_ENGINE_PATCH: COP-ENG-303 - a long frame also suspends Lua.
    // Count updates past the deadline. A single hitch crosses it only once.
    if (Device.dwTimeGlobal - m_autodrive_at > 1250)
        ++m_autodrive_overdue_updates;
    if (m_autodrive_overdue_updates >= 3 || !AutodriveAvailable() ||
        !b_engine_on || XFORM().j.y < .6f)
    {
        EndAutodrive();
        return;
    }

    // COP_ENGINE_PATCH: COP-ENG-298 - check the hinges only during the initial departure.
    if (m_autodrive_started_at != 0)
    {
        if (!AutodriveDoorsClosed())
        {
            if (Device.dwTimeGlobal - m_autodrive_started_at >= 4500)
                EndAutodrive();
            return;
        }
        m_autodrive_started_at = 0;
    }

    const Fvector velocity = CurrentVel();
    const float longitudinal = velocity.dotproduct(XFORM().k);
    const float horizontal = _sqrt(velocity.x*velocity.x + velocity.z*velocity.z);
    const float target = _abs(m_autodrive_speed);
    if (target < .05f || longitudinal*m_autodrive_speed < -.4f ||
        horizontal > target + .75f)
    {
        if (e_state_drive != neutral)
        {
            Unclutch();
            NeutralDrive();
        }
        if (target < .05f || longitudinal*m_autodrive_speed < -.4f)
            HandBreak();
        else
            for (SWheelBreak& wheel : m_breaking_wheels)
                wheel.Break(.4f);
    }
    else
    {
        ReleaseHandBreak();
        if (m_autodrive_speed < 0.f && (CurrentTransmission() != 0 || e_state_drive != drive))
            DriveBack();
        else if (m_autodrive_speed > 0.f && (CurrentTransmission() == 0 || e_state_drive != drive))
            DriveForward();
        else if (!m_dcp_drive_pending)
            for (SWheelDrive& wheel : m_driving_wheels)
                wheel.Drive();
    }

    const float steer = (target > .05f) ? m_autodrive_steer : 0.f;
    if (_abs(steer) < .025f)
    {
        if (e_state_steer != idle)
            SteerIdle();
    }
    else
    {
        m_steering_limit_factor = _abs(steer);
        if (steer > 0.f)
            SteerRight();
        else
            SteerLeft();
    }
}
