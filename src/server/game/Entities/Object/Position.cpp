#include "Position.hpp"
#include "ByteBuffer.h"

#include <G3D/g3dmath.h>

#include <sstream>

bool Position::operator==(Position const &a)
{
    return G3D::fuzzyEq(a.m_positionX, m_positionX)
            && G3D::fuzzyEq(a.m_positionY, m_positionY)
            && G3D::fuzzyEq(a.m_positionZ, m_positionZ)
            && G3D::fuzzyEq(a.m_orientation, m_orientation);
}

std::string Position::ToString() const
{
    std::stringstream ss;
    ss << "X: " << m_positionX << " Y: " << m_positionY << " Z: " << m_positionZ << " O: " << m_orientation;
    return ss.str();
}

ByteBuffer& operator>>(ByteBuffer& buf, Position::XYZOStreamer const& streamer)
{
    float x, y, z, o;
    buf >> x >> y >> z >> o;
    streamer.m_pos->Relocate(x, y, z, o);
    return buf;
}

ByteBuffer& operator<<(ByteBuffer& buf, Position::XYZStreamer const& streamer)
{
    float x, y, z;
    streamer.m_pos->GetPosition(x, y, z);
    buf << x << y << z;
    return buf;
}

ByteBuffer& operator>>(ByteBuffer& buf, Position::XYZStreamer const& streamer)
{
    float x, y, z;
    buf >> x >> y >> z;
    streamer.m_pos->Relocate(x, y, z);
    return buf;
}

ByteBuffer& operator<<(ByteBuffer& buf, Position::XYZOStreamer const& streamer)
{
    float x, y, z, o;
    streamer.m_pos->GetPosition(x, y, z, o);
    buf << x << y << z << o;
    return buf;
}
