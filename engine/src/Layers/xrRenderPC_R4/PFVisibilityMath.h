#pragma once

// COP_ENGINE_PATCH: COP-ENG-343
// COP_ENGINE_PATCH: COP-ENG-344
// Pure geometry, independent of the device, CDB and renderer state. All tests
// fail open. No texel centre samples, hole filling or depth interpolation.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace PFVisibilityMath
{
    struct V
    {
        float c[3];
        float operator[](int i) const { return c[i]; }
        V operator+(V v) const { return {c[0]+v[0], c[1]+v[1], c[2]+v[2]}; }
        V operator-(V v) const { return {c[0]-v[0], c[1]-v[1], c[2]-v[2]}; }
        V operator*(float s) const { return {c[0]*s, c[1]*s, c[2]*s}; }
        V abs() const { return {std::fabs(c[0]), std::fabs(c[1]), std::fabs(c[2])}; }
        float dot(V v) const { return c[0]*v[0] + c[1]*v[1] + c[2]*v[2]; }
        float length() const { return std::sqrt(dot(*this)); }
        V cross(V v) const
        {
            return {c[1]*v[2]-c[2]*v[1], c[2]*v[0]-c[0]*v[2], c[0]*v[1]-c[1]*v[0]};
        }
        bool valid() const { return abs()[0]<1.e5f && abs()[1]<1.e5f && abs()[2]<1.e5f; }
    };

    struct Triangle
    {
        V v[3], centre, normal;
        float area2;
        bool init(V a, V b, V d)
        {
            v[0]=a; v[1]=b; v[2]=d;
            centre = (a+b+d)*(1.f/3);
            normal = (b-a).cross(d-a);
            area2 = normal.length();
            if (!(area2 > 2.f) || !a.valid() || !b.valid() || !d.valid()) return false;
            normal = normal*(1.f/area2);
            return true;
        }
    };

    struct Interval
    {
        float lo, hi;
        // Bound each ratio independently. Using the smallest denominator for
        // both ends can underestimate a box entirely to one side of the eye.
        static Interval divide(float p, float extent, float w0, float w1)
        {
            float a = p-extent, b = p+extent;
            return {a/(a<0 ? w0 : w1), b/(b>0 ? w0 : w1)};
        }
        bool interior() const { return lo>-.999f && hi<.999f && lo<=hi; }
    };

    struct Row
    {
        V axis;
        float offset;
        float eval(V p) const { return axis.dot(p)+offset; }
    };

    // COP-ENG-343. In each tile a bit means the entire subcell belongs to
    // one solid triangle. The common depth is an upper bound for every bit.
    struct Mask
    {
        static constexpr int W=128, H=72;
        struct Tile { std::uint32_t bits; float farW; };
        Tile tiles[H/4][W/8];
        Row x,y,w;
        bool any;
        void clear(Row xAxis, Row yAxis, Row wAxis)
        {
            x=xAxis; y=yAxis; w=wAxis;
            for (auto& row : tiles)
                for (auto& t : row)
                    t={0,0.f};
            any=false;
        }

        void raster(const Triangle& f)
        {
            float px[3], py[3], depth=0;
            float x0=float(W), y0=float(H), x1=0, y1=0;
            for (int i=0; i!=3; ++i)
            {
                const float z=w.eval(f.v[i]);
                if (!(z>1.f && z<200.f)) return;
                px[i]=(x.eval(f.v[i])/z+1.f)*(W*.5f);
                py[i]=(y.eval(f.v[i])/z+1.f)*(H*.5f);
                if (!(std::fabs(px[i])<4096 && std::fabs(py[i])<4096)) return;
                x0=std::min(x0,px[i]); y0=std::min(y0,py[i]);
                x1=std::max(x1,px[i]); y1=std::max(y1,py[i]);
                depth=std::max(depth,z);
            }
            if (x1-x0<1 || y1-y0<1) return;
            const float area=(px[1]-px[0])*(py[2]-py[0])-(px[2]-px[0])*(py[1]-py[0]);
            if (std::fabs(area)<4.f) return;
            const float sign=area>0 ? 1.f : -1.f;
            // Minimise the signed edge equation across all four corners,
            // plus a border. Only triangles fully in front of near are used.
            float ax[3], ay[3], offset[3];
            for (int i=0; i!=3; ++i)
            {
                const int j=(i+1)%3;
                ax[i]=sign*(py[i]-py[j]);
                ay[i]=sign*(px[j]-px[i]);
                offset[i]=-px[i]*ax[i]-py[i]*ay[i]-
                    .625f*(std::fabs(ax[i])+std::fabs(ay[i]));
            }
            const int xmax=std::min(W-1,int(x1)), ymax=std::min(H-1,int(y1));
            for (int j=std::max(0,int(y0)); j<=ymax; ++j)
            {
                const float cy=float(j)+.5f;
                const float a=ay[0]*cy+offset[0], b=ay[1]*cy+offset[1], c=ay[2]*cy+offset[2];
                for (int i=std::max(0,int(x0)); i<=xmax; ++i)
                {
                    const float cx=float(i)+.5f;
                    if (!(ax[0]*cx+a>0.f && ax[1]*cx+b>0.f && ax[2]*cx+c>0.f)) continue;
                    Tile& t=tiles[j/4][i/8];
                    const std::uint32_t bit=1u<<((j%4)*8+i%8);
                    if (t.bits & bit) continue;
                    t.bits|=bit;
                    t.farW=std::max(t.farW,depth);
                    any=true;
                }
            }
        }

        bool hidden(V centre, V radius, float w0, float w1) const
        {
            auto a=Interval::divide(x.eval(centre),x.axis.abs().dot(radius),w0,w1);
            auto b=Interval::divide(y.eval(centre),y.axis.abs().dot(radius),w0,w1);
            if (!a.interior() || !b.interior()) return false;
            // Query a larger rectangle, including a half-subcell guard.
            const int left=int(std::floor((a.lo+1.f)*(W*.5f)-.5f));
            const int right=int(std::floor((a.hi+1.f)*(W*.5f)+.5f));
            const int bottom=int(std::floor((b.lo+1.f)*(H*.5f)-.5f));
            const int top=int(std::floor((b.hi+1.f)*(H*.5f)+.5f));
            if (left<0 || bottom<0 || right>=W || top>=H) return false;
            for (int ty=bottom/4; ty<=top/4; ++ty)
            for (int tx=left/8; tx<=right/8; ++tx)
            {
                const Tile& t=tiles[ty][tx];
                if (!t.bits || !(w0>t.farW+.5f)) return false;
                const int i=std::max(0,left-tx*8), j=std::min(7,right-tx*8);
                const int k=std::max(0,bottom-ty*4), l=std::min(3,top-ty*4);
                const auto rowBits=((255u<<i)&(255u>>(7-j))) * 0x01010101u;
                const auto need=rowBits & (~0u<<(8*k)) & (~0u>>(8*(3-l)));
                if ((t.bits & need)!=need) return false;
            }
            return true;
        }
    };

    // COP-ENG-344. A view-independent visibility set for a half-metre observer
    // cell. Each angular bin stores the beginning of a fully hidden half-line.
    // Unknown regions (including cube seams) always remain potentially visible.
    struct Cell
    {
        static constexpr int N=24;
        float depth[6][N][N];
        V origin;
        bool any;
        static V centre(V p)
        {
            return {(std::floor(2*p[0])+.5f)*.5f, (std::floor(2*p[1])+.5f)*.5f,
                (std::floor(2*p[2])+.5f)*.5f};
        }
        void clear(V centrePoint)
        {
            origin=centrePoint;
            for (auto& face:depth)
                for (auto& row:face)
                    for (float& d:row) d=std::numeric_limits<float>::max();
            any=false;
        }
        void add(const Triangle& f)
        {
            const float front=f.normal.dot(origin-f.v[0]);
            if (!(front>2.f)) return;
            V plane[4];
            float margin[4];
            float start=16.f;
            for (auto v : f.v) start=std::max(start,(v-origin).length()+.5f);
            // Rays use X = O + t*D, |D| <= sqrt(3), t >= start.
            // For E anywhere in the cell |E-O| <= sqrt(3)/4 < .434.
            // An edge normal n(E) = edge x (E-A) changes by <= .434*|edge|.
            // n(E).(O-E) = n(O).(O-E) is bounded by .434*|n(O)|.
            // Thus each inequality below contains the entire eye cell,
            // not just a ray cast at its centre or a few sampled views.
            for (int i=0; i<3; ++i)
            {
                const V edge=f.v[(i+1)%3]-f.v[i];
                V n=edge.cross(origin-f.v[i]);
                const float length=n.length();
                if (!(length>.001f)) return;
                if (n.dot(f.v[(i+2)%3]-f.v[i])<0.f) n=n*(-1.f);
                plane[i]=n*(1.f/length);
                margin[i]=.434f*(1.733f*edge.length()/length+1.f/start)+.002f;
            }
            // X must also lie beyond the wall plane.
            plane[3]=f.normal*(-1.f);
            margin[3]=(front+.5f)/start;
            for (int face=0; face!=6; ++face)
            {
                const int axis=face/2, u=(axis+1)%3, v=(axis+2)%3;
                const float sign=face%2 ? -1.f : 1.f;
                float a[4],b[4],c[4];
                bool possible=true;
                for (int k=0; k!=4; ++k)
                {
                    a[k]=plane[k][u]; b[k]=plane[k][v];
                    const float extent=std::fabs(a[k])+std::fabs(b[k]);
                    c[k]=sign*plane[k][axis]-margin[k]-extent/N;
                    if (c[k]+extent<=0.f) { possible=false; break; }
                }
                if (!possible) continue;
                for (int j=0; j<N; ++j)
                {
                    const float y=(2*j+1.f)/N-1.f;
                    float t[4];
                    for (int k=0; k<4; ++k) t[k]=b[k]*y+c[k];
                    for (int i=0; i<N; ++i)
                    {
                        const float x=(2*i+1.f)/N-1.f;
                        if (!(a[0]*x+t[0]>0 && a[1]*x+t[1]>0 &&
                              a[2]*x+t[2]>0 && a[3]*x+t[3]>0)) continue;
                        depth[face][j][i]=std::min(depth[face][j][i],start);
                        any=true;
                    }
                }
            }
        }

        bool hidden(V boxCentre, V radius) const
        {
            const V delta=boxCentre-origin, d=delta.abs();
            int axis=d[0]>d[1] ? 0 : 1;
            if (d[2]>d[axis]) axis=2;
            const float lo=d[axis]-radius[axis], hi=d[axis]+radius[axis];
            if (!(lo>16.f)) return false;
            const int face=2*axis+(delta[axis]<0.f ? 1 : 0);
            const int u=(axis+1)%3, v=(axis+2)%3;
            auto x=Interval::divide(delta[u],radius[u],lo,hi);
            auto y=Interval::divide(delta[v],radius[v],lo,hi);
            if (!x.interior() || !y.interior()) return false;
            const int left=int((x.lo+1.f)*(N*.5f)), right=int((x.hi+1.f)*(N*.5f));
            const int bottom=int((y.lo+1.f)*(N*.5f)), top=int((y.hi+1.f)*(N*.5f));
            for (int j=bottom; j<=top; ++j)
                for (int i=left; i<=right; ++i)
                    if (!(lo>depth[face][j][i])) return false;
            return true;
        }
    };
}
