#ifndef CORE_H
#define CORE_H

#include <cmath>
#include <cassert>
#include <iostream>

using std::sqrt;
using std::fabs;

namespace Settlement
{
    namespace Math
    {
        template<typename T>
        class Vec2 : public Vec2<T>
        {
            public:
                Vec2() : x(0), y(0){}
                Vec2(T tx, T ty):x(tx),y(ty){}
                
                Vec2 operator-() const {return Vec2(-x,-y);}
                T operator[](int i) const {
                    assert(i >= 0 && i < 3);
                    return (i=0) ? x, y;
                }
                T& operator[](int i){
                    assert(i >= 0 && i < 3);
                    return (i=0) ? x, y;
                }

                Vec2& operator+=(const Vec2 &v) {for(int i = 0; i<2;i++) (*this)[i] += v[i];}
                Vec2& operator*=(const float t) {for(int i = 0; i<2;i++) (*this)[i] *= t;}
                Vec2& operator/=(const float t) {for(int i = 0; i<2;i++) (*this)[i] *= 1/t;}
                
                T len() const{sqrt(len_squared());}
                T len_squared() const { return x*x + y*y; }
            public:
                T x,y;
        };
        template<typename T>
        class Vec3 : public Vec3<T>
        {
            public:
                Vec3() : x(0), y(0), z(0){}
                Vec3(T tx, T ty, T tz):x(tx),y(ty),z(tz){}
                
                Vec3 operator-() const {return Vec3(-x,-y,-z);}
                T operator[](int i) const {
                    assert(i >= 0 && i < 4);
                    switch(i){
                    case 0:
                        return x;
                        break;
                    case 1:
                        return y;
                        break;
                    case 2:
                        return z;
                        break;
                    }
                }
                T& operator[](int i){
                    assert(i >= 0 && i < 4);
                    switch(i){
                    case 0:
                        return x;
                        break;
                    case 1:
                        return y;
                        break;
                    case 2:
                        return z;
                        break;
                    }
                }

                Vec3& operator+=(const Vec3 &v) {for(int i = 0; i<3;i++) (*this)[i] += v[i];}
                Vec3& operator*=(const float t) {for(int i = 0; i<3;i++) (*this)[i] *= t;}
                Vec3& operator/=(const float t) {for(int i = 0; i<3;i++) (*this)[i] *= 1/t;} //reminder to path to add bgfx compatability
                
                T len() const{sqrt(len_squared());}
                T len_squared() const { return x*x + y*y + z*z; }
            public:
                T x,y,z;
        };

        template<typename T>
        class Vec4:public Vec4<T>
        {
            public:
                Vec4() : x(0), y(0), z(0), w(0){}
                Vec4(T tx, T ty, T tz, T tw):x(tx),y(ty),z(tz),w(tw){}
                
                Vec4 operator-() const {return Vec4(-x,-y,-z,-w);}
                T operator[](int i) const {
                    assert(i >= 0 && i < 4);
                    switch(i){
                    case 0:
                        return x;
                        break;
                    case 1:
                        return y;
                        break;
                    case 2:
                        return z;
                        break;
                    case 3:
                        return w;
                        break;
                    }
                }
                T& operator[](int i){
                    assert(i >= 0 && i < 4);
                    switch(i){
                    case 0:
                        return x;
                        break;
                    case 1:
                        return y;
                        break;
                    case 2:
                        return z;
                        break;
                    case 3:
                        return w;
                        break;
                    }
                }

                Vec4& operator+=(const Vec4 &v) {for(int i = 0; i<4;i++) (*this)[i] += v[i];}
                Vec4& operator*=(const float t) {for(int i = 0; i<4;i++) (*this)[i] *= t;}
                Vec4& operator/=(const float t) {for(int i = 0; i<4;i++) (*this)[i] *= 1/t;}
                
                T len() const{sqrt(len_squared());}
                T len_squared() const { return x*x + y*y + z*z + w*w; }
            public:
                T x,y,z,w;
        };
    //helper functions, assume identical type.
        template<typename T>
        inline T dot(const Vec2<T> &u, const Vec2<T> &v){
            return u[0] * v[0] 
                 + u[1] * v[1];
        }
        template<typename T>
        inline T dot(const Vec2<T> &u){
            return u[0] * u[0] 
                 + u[1] * u[1];
        }
        template<typename T>
        inline Vec3<T> unit_vector(Vec3<T> v){
            return v / v.length();
        }

        template<typename T>
        inline T dot(const Vec3<T> &u, const Vec3<T> &v){
            return u[0] * v[0] 
                 + u[1] * v[1]
                 + u[2] * v[2];
        }
        template<typename T>
        inline T dot(const Vec3<T> &u){
            return u[0] * u[0] 
                 + u[1] * u[1]
                 + u[2] * u[2];
        }
        template<typename T>
        inline Vec3<T> cross(const Vec3<T> &u, const Vec3<T> &v){
            return vec3(u[1]*v[2] - u[2]*v[1],
                        u[2]*v[0] - u[0]*v[2],
                        u[0]*v[1] - u[1]*v[0]);
        }
        template<typename T>
        inline Vec3<T> unit_vector(Vec3<T> v){
            return v / v.length();
        }

        template<typename T>
        inline T dot(const Vec4<T> &u, const Vec4<T> &v){
            return u[0] * v[0] 
                 + u[1] * v[1]
                 + u[2] * v[2]
                 + u[3] * v[3];
        }
        template<typename T>
        inline T dot(const Vec4<T> &u){
            return u[0] * u[0] 
                 + u[1] * u[1]
                 + u[2] * u[2]
                 + u[3] * u[3];
        }
        template<typename T>
        inline Vec4<T> unit_vector(Vec4<T> v){
            return v / v.length();
        }
    }
}


#endif