#include <iostream>
#include <cmath>
#include <vector>
#include <cstring>
#include <thread>
#include <chrono>
using namespace std;

#define float double
int width,height;

 
struct Vec3{
    int n,m;
    vector<vector<float>> nums;
    Vec3(int n_=0, int m_=0) : n(n_), m(m_), nums(n,vector<float>(m, 0.0f) ){}

   Vec3 operator*(const Vec3& other){
        Vec3 mult(n, other.m);
        for(int i=0;i<n;i++){
            for(int j=0;j<other.m;j++){
                for(int k=0;k<m;k++){
                    mult.nums[i][j]+=nums[i][k]*other.nums[k][j];
                }
            }
        }
        return mult;
    }

};

string renderDonut (float A, float B){
    float lx = 0, ly = 1.0f, lz = -1.0f;
    float sumnorm = lx*lx + ly*ly+ lz*lz;
    float oosqrt = 1/sqrt(sumnorm);
    float cosA = cos(A), cosB = cos(B);
    float sinA = sin(A), sinB = sin(B); 
    float R1 = 1.0f, R2 = 2.0f;
    float K2 = 5.0f, K1 = width*K2*2.0f/(8.0f*(R1+R2));
    // K1 = width*1.0f;
    Vec3 rotA(3,3);
    rotA.nums = {{1.0f, 0.0f, 0.0f},{0.0f, cosA, sinA},{0.0f, -sinA, cosA}};
    Vec3 rotB(3,3);
    rotB.nums = {{cosB, sinB, 0.0f},{-sinB, cosB,0.0f}, {0.0f, 0.0f, 1.0f}};
    Vec3 normal_point(1,3);
    Vec3 rotPhi(3,3); 
    Vec3 circle_point(1,3);
    string gradient = ".:!/r(l1Z4H9W8$@";
    // gradient = ".,-~:;=!*#$@";
    // vector<vector<char>> screen(height, vector<char>(width, ' '));
    vector<vector<float>> zbuffer(height, vector<float>(width, -10000));
    char screen[width * height + 1];
    screen[width * height] = '\0';
     for (int i = 0; i < width * height; i++) screen[i] = ' ';

    for (float theta = 0; theta < 2 * M_PI; theta += 0.07) {
        float costheta = cos(theta), sintheta = sin(theta);
        circle_point.nums = {{R1*costheta + R2, 0.0f, R1*sintheta}};
        for (float phi = 0; phi < 2 * M_PI; phi += 0.02) {
            
        
            float cosphi = cos(phi), sinphi = sin(phi);
            
           
            

           
            rotPhi.nums = {{cosphi, -sinphi, 0.0f},
                        {sinphi, cosphi, 0.0f},
                        {0.0f, 0.0f, 1.0f}};

            auto xyzmult =   circle_point * rotPhi*rotA*rotB ;
            float x ;//= (R2 + R1 * costheta) * cosphi ;
            float y  ;//= -(R2 + R1 * costheta) * sinphi* 17.0f/25.0f;
            float z  ;//= R1 * sintheta;
            
            x = xyzmult.nums[0][0];
            y = xyzmult.nums[0][1]*17.0f/25.0f;
            z = xyzmult.nums[0][2];
            float ooz = 1/(z+K2);
            
            y*= 17.0f/24.0f;
            int dx ;//= (int)((x + 2.0) * (width / 4.0));
            int dy ;//= (int)((y + 1.0) * (height / 2.0));
            dx = (int)width/2+K1*x*ooz;
            dy = (int)height/2+K1*y*ooz;
            if (dx<0||dx>=width||dy<0||dy>=height) continue;
            if(ooz<=zbuffer[dy][dx]) continue;
            zbuffer[dy][dx]=ooz;
            
            float nx = costheta ;
            float ny = 0.0f ;
            float nz = sintheta;
            
            normal_point.nums = {{costheta, 0.0f, sintheta}};
            auto normmult = normal_point*rotPhi*rotA*rotB;//*rotA*rotB;
            nx = normmult.nums[0][0];
            ny = -normmult.nums[0][1];
            nz = normmult.nums[0][2];
            // источник света (смотрит из (lx, ly, lz))
            
            
            
            // яркость = dot product нормали и света
             float scalarproduct = nx*lx + ny*ly + nz*lz; 
            
            if(scalarproduct<0) scalarproduct=0.0f;
            scalarproduct*=oosqrt;
            int lumi = scalarproduct * (gradient.size()-1);
                
            screen[dy*width+dx] = gradient[lumi]; 
         // if (scalarproduct > 0 && ooz > zbuffer[dy][dx]) {
            //     zbuffer[dy][dx] = ooz;
            //     int lumi = scalarproduct * (gradient.size()-1);
                
            // }
            
            
            // screen[dy][dx] = gradient[lumi];

            
        }
    }
    return screen;
}

string renderCube(float A,float B){
    float lx = 0.0f, ly = 0.0f, lz = -2.0f;
    float sumnorm = lx*lx + ly*ly+ lz*lz;
    float oosqrt = 1/sqrt(sumnorm);
    float cosA = cos(A), cosB = cos(B);
    float sinA = sin(A), sinB = sin(B); 
    float s = 3.0f;
    float K2 = 10.0f, K1 = width*K2*2.0f/(12.0f*(s));
    // K1 = width*1.0f;
    Vec3 rotA(3,3);
    rotA.nums = {{1.0f, 0.0f, 0.0f},{0.0f, cosA, sinA},{0.0f, -sinA, cosA}};
    Vec3 rotB(3,3);
    rotB.nums = {{cosB, sinB, 0.0f},{-sinB, cosB,0.0f}, {0.0f, 0.0f, 1.0f}};
    Vec3 normal_point(1,3);
    Vec3 rotPhi(3,3); 
    Vec3 xyz_point(1,3);
    string gradient = ".:!/r(l1Z4H9W8$@";
    // gradient = ".,-~:;=!*#$@";
    
    vector<vector<float>> zbuffer(height, vector<float>(width, 0));
    char screen[width * height + 1];
    screen[width * height] = '\0';
     for (int i = 0; i < width * height; i++) screen[i] = ' ';
    
    auto updlight = [&](float x, float y, float z, float nx, float ny, float nz){
       
        xyz_point.nums = {{x,y,z}};
        normal_point.nums = {{nx,ny,nz}};
            // y*= 17.0f/24.0f;
            auto xyzmult = xyz_point*rotA*rotB;
            x = xyzmult.nums[0][0];
            y = xyzmult.nums[0][1];
            z = xyzmult.nums[0][2];
             float ooz = 1.0f / (z + K2);
            auto nmult = normal_point*rotA*rotB;
            nx = nmult.nums[0][0];
            ny = nmult.nums[0][1];
            nz = nmult.nums[0][2];
            int dx,dy;
            dx = (int)width/2+K1*x*ooz;
            dy = (int)height/2+K1*y*ooz;
            if (dx<0||dx>=width||dy<0||dy>=height) return;
            if(ooz<=zbuffer[dy][dx]) return;
            zbuffer[dy][dx]=ooz;
            // auto normmult = normal_point*rotA*rotB;//*rotA*rotB;
            // nx = normmult.nums[0][0];
            // ny = -normmult.nums[0][1];
            // nz = normmult.nums[0][2];
            // источник света (смотрит из (lx, ly, lz))
            
            
            
            // яркость = dot product нормали и света
             float scalarproduct = nx*lx + ny*ly + nz*lz; 
            
            if(scalarproduct<0) scalarproduct=0.0f;
            scalarproduct/=sqrt(sumnorm);
            int lumi = scalarproduct * (gradient.size()-1);
                
            screen[dy*width+dx] = gradient[lumi]; 

    };
    float s2 = s/2;
    for(float x= -s2;x<=s2;x+=0.07){
        for(float y = -s2;y<=s2;y+=0.07)
    { 
           updlight(x,y,-s2, 0.0 ,0.0, -1.0);

            updlight(x,y,s2, 0.0 ,0.0, 1.0);
            
            

        }
    }
    for (float z = -s2; z <= s2; z += 0.07) {
    for (float y = -s2; y <= s2; y += 0.07) {
        updlight(-s2, y, z, -1.0, 0.0, 0.0);  
        updlight( s2, y, z,  1.0, 0.0, 0.0);  
        }
    }

    
    for (float x = -s2; x <= s2; x += 0.07) {
        for (float z = -s2; z <= s2; z += 0.07) {
            updlight(x, -s2, z, 0.0, -1.0, 0.0);  
            updlight(x,  s2, z, 0.0,  1.0, 0.0);  
        }
    }


    return screen;

}



int main() {
     
    width = 80, height = 24;
    // string screen = renderCube(0, 0);
    // for (int i = 0; i < height; i++) {
    //         for (int j = 0; j < width; j++) {
    //             cout << screen[i * width + j];
    //         }
    //         cout << "\n";
    //     }
    for(int frame = 0; frame < 2000; frame++) {
        // Очистка экрана (ANSI escape sequences)
        cout << "\033[2J\033[H"; 
        
 
        float A = frame * 0.05f;  // поворот вокруг оси X
        float B = frame * 0.03f;  // поворот вокруг оси Z
        
        string screen = renderCube(A, B);
        
  
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                cout << screen[i * width + j];
            }
            cout << "\n";
        }
        
 
    }
}
