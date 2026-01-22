#include <stdio.h>
#include <cmath>

struct vec4{
    float r,g,b,a;
};
struct vec2{
    float x,y;
    vec4 xyyx() const{
        return vec4{x,y,y,x};
    }
    vec2 yx() const{
        return vec2{y,x};
    }
};

vec2 operator *(const vec2 &v, float f){
    return vec2{v.x*f, v.y*f};
}
vec2 operator *(const vec2 &v1, const vec2 &v2){
    return vec2{v1.x*v2.x,v1.y*v2.y};
}
vec2 operator /(const vec2 &v, float f){
    return vec2{v.x/f, v.y/f};
}
vec2 operator /(const vec2 &v1, const vec2 &v2){
    return vec2{v1.x/v2.x, v1.y/v2.y};
}
vec2 operator +(const vec2 &v1, const vec2 &v2){
    return vec2{v1.x+v2.x, v1.y+v2.y};
}
vec2 operator +(const vec2 &v, float f){
    return vec2{v.x+f, v.y+f};
}
vec2 &operator +=(vec2 &v1, const vec2 &v2){
    v1 = v1 + v2;
    return v1;
}
vec2 &operator +=(vec2 &v, float f){
    v = v+f;
    return v;
}
float dot(const vec2 &v1, const vec2 &v2){
    return v1.x*v2.x + v1.y*v2.y;
}
vec2 operator -(const vec2 &v1, const vec2 &v2){
    return vec2{v1.x-v2.x, v1.y-v2.y};
}
vec2 operator -(const vec2 &v, float f){
    return vec2{v.x-f,v.y-f};
}
vec2 cos(const vec2 &v){
    return vec2{cosf(v.x),cosf(v.y)};
}
vec2 sin(const vec2& v){
    return vec2{sinf(v.x),sinf(v.y)};
}
vec2 abs(const vec2& v){ 
    return vec2{fabsf(v.x),fabsf(v.y)};
}

vec4 operator + (const vec4& v1, const vec4& v2){
    return vec4{v1.r+v2.r,v1.g+v2.g,v1.b+v2.b,v1.a+v2.a};
}
vec4 operator + (const vec4& v, float f){
    return vec4{v.r+f,v.g+f,v.b+f,v.a+f};
}
vec4 &operator += (vec4& v1, const vec4& v2){
    v1 = v1 + v2;
    return v1;
}
vec4 &operator += (vec4& v, float f){
    v = v + f;
    return v;
}
vec4 operator - (const vec4& v1, const vec4& v2){
    return vec4{v1.r-v2.r,v1.g-v2.g,v1.b-v2.b,v1.a-v2.a};
}
vec4 operator - (const vec4& v, float f){
    return vec4{v.r-f,v.g-f,v.b-f,v.a-f};
}
vec4 operator -(float f, const vec4& v){
    return vec4{f-v.r,f-v.g,f-v.b,f-v.a};
}
vec4 operator * (const vec4& v, float f){
    return vec4{v.r*f,v.g*f,v.b*f,v.a*f};
}
vec4 operator *(float f, const vec4& v){
    return vec4{v.r*f,v.g*f,v.b*f,v.a*f};
}
vec4 operator * (const vec4& v1, const vec4& v2){
    return vec4{v1.r*v2.r,v1.g*v2.g,v1.b*v2.b,v1.a*v2.a};
}
vec4 operator / (const vec4 &v1, const vec4 &v2){
    return vec4{v1.r/v2.r,v1.g/v2.g,v1.b/v2.b,v1.a/v2.a};
}
float dot(const vec4& v1, const vec4& v2){
    return v1.r*v2.r + v1.g*v2.g + v1.b*v2.b + v1.a*v2.a;
}
vec4 abs(const vec4& v){
    return vec4{fabsf(v.r),fabsf(v.g),fabsf(v.b),fabsf(v.a)};
}
vec4 sin(const vec4& v){
    return vec4{sinf(v.r),sinf(v.g),sinf(v.b),sinf(v.a)};
}
vec4 cos(const vec4& v){
    return vec4{cosf(v.r),cosf(v.g),cosf(v.b),cosf(v.a)};
}
vec4 tanh(const vec4& v){
    return vec4{tanhf(v.r),tanhf(v.g),tanhf(v.b),tanhf(v.a)};
}
vec4 exp(const vec4& v){
    return vec4{expf(v.r),expf(v.g),expf(v.b),expf(v.a)};
}

int main(){
    char buf[256];
    for(int i=0;i<240;++i){
        float t = ((float)i)/60;
        snprintf(buf,sizeof(buf),"output-%02d.ppm",i);
        const char* output_path = buf;
        FILE *f = fopen(output_path, "wb");
        int w = 16*60;
        int h = 9*60;
        vec2 r = {(float)w,(float)h};
        fprintf(f,"P6\n");
        fprintf(f,"%d %d\n",w,h);
        fprintf(f,"255\n");
        for(int y=0;y<h;++y){
            for(int x=0;x<w;++x){
                vec2 FC = {(float)x,(float)y};
                vec4 o{0,0,0,0};
                vec2 p = (FC*2.0-r)/r.y;
                vec2 l = vec2{0.0,0.0} + 4.0 - 4.0 * fabsf(0.7 - dot(p,p));
                vec2 v = p * l;
                for (float j_val = 1.0; j_val <= 8.0; j_val += 1.0) {
                    vec2 j = {j_val,j_val};
                    o += (sin(v.xyyx()) + 1.0) * fabsf(v.x - v.y);
                    v += cos(v.yx() * j.y + j + t) / j.y + 0.7;
                }
                vec4 divisor = o;
                if (fabsf(divisor.r) < 0.0001f && fabsf(divisor.g) < 0.0001f && 
                    fabsf(divisor.b) < 0.0001f && fabsf(divisor.a) < 0.0001f) {
                    divisor = vec4{1.0, 1.0, 1.0, 1.0};
                }
                o = tanh(4.0 * exp(l.x - 4.0 - p.y * vec4{-1, 1, 2, 0}) / divisor);
                unsigned char r_val = (unsigned char)(fmaxf(0.0, fminf(1.0, o.r)) * 255);
                unsigned char g_val = (unsigned char)(fmaxf(0.0, fminf(1.0, o.g)) * 255);
                unsigned char b_val = (unsigned char)(fmaxf(0.0, fminf(1.0, o.b)) * 255);
                fputc(r_val,f);
                fputc(g_val,f);
                fputc(b_val,f);
            }
        }
        fclose(f);
        printf("Generated %s\n",output_path);
    }
    return 0;
}