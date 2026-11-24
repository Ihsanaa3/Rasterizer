#include<tgaimage.h> 
#include<cmath> 
#include<fstream> 
#include<iostream> 
#include<vector>  
#include<array> 
#include<algorithm>
#include"extraFunctions.h" 
#include"relativeResPath.h"
#include"drawTools.h" 


constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255}; 

constexpr int width = 980; 
constexpr int height = 980; 


std::vector<std::array<int, 2>> coordsInts(int ax, int ay, int bx, int by){
    std::vector<std::array<int, 2>> coords; 
    bool steep = std::abs(ax-bx) < std::abs(ay-by);
    if (steep) {
        std::swap(ax, ay);
        std::swap(bx, by);
    } 
    if (ax>bx) {
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    int y = ay;
    int ierror = 0;
    for (int x=ax; x<=bx; x++) {
        if (steep) // if transposed, de−transpose
            coords.push_back({y, x}); 
        else
            coords.push_back({x, y});
        ierror += 2 * std::abs(by-ay);
        y += (by > ay ? 1 : -1) * (ierror > bx - ax);
        ierror -= 2 * (bx-ax)   * (ierror > bx - ax);
    }

    return coords; 
}

std::vector<std::array<int, 2>> getSortedTriangleCoords(int ax, int ay, int bx, int by, int cx, int cy){
    std::vector<std::array<int, 2>> coordsab = coordsInts(ax, ay, bx, by); 
    std::vector<std::array<int, 2>> coordsbc = coordsInts(cx, cy, bx, by); 
    std::vector<std::array<int, 2>> coordsac = coordsInts(ax, ay, cx, cy);  
    std::vector<std::array<int, 2>> coords; 

    for(auto& v: coordsab){coords.push_back(v); }
    for(auto& v: coordsbc){coords.push_back(v); }
    for(auto& v: coordsac){coords.push_back(v); }

    std::sort(coords.begin(), coords.end(), [](const auto& a, const auto& b) {return a[1] > b[1];});   

    return coords; 
}

void triangleFill(int ax, int ay, int bx, int by, int cx, int cy,  
    TGAImage& framebuffer, TGAColor col = white)
{ 
    std::vector<std::array<int, 2>> coords = getSortedTriangleCoords(ax, ay, bx, by, cx, cy); 
    std::vector<int> ys ={ay, by, cy}; 

    int max_y = *std::max_element(ys.begin(), ys.end());
    int min_y = *std::min_element(ys.begin(), ys.end());

    for(int i = max_y; i >= min_y; i--){
        int min_x = 1e9;
        int max_x = -1e9;
        bool found = false;

        for(auto& v: coords){
            if(v[1] == i){
                if(v[0] < min_x) min_x = v[0];
                if(v[0] > max_x) max_x = v[0];
                found = true;
            }
        }

        if(!found){
            continue; 
        }

        if(min_x == max_x){
            framebuffer.set(min_x, i, col); 
        } else {
            drt::drawLine4(min_x, i, max_x, i, framebuffer, col); 
        }
    }
}


int main(int argc, char** argv){ 
    std::vector<std::string> vectorsCoordsFromText;  
    std::vector<float> vectorCoordsFloat; 
    std::vector<int> vectorCoordsInt; 

    std::vector<std::string> faceIndicesFromText; 
    std::vector<std::string> faceIndicesWithSlashes; 
    std::vector<int> faceIndicesInt; 
    TGAImage framebuffer(width, height, TGAImage::RGB); 

    std::string diabloText; 

    std::ifstream diabloOBJ(rrp::getObjsPath() + "diablo3_pose.obj"); 

    while(std::getline(diabloOBJ, diabloText)){
        if(diabloText[0] == 'v' && diabloText[1] == ' '){ 
            vectorsCoordsFromText.push_back(diabloText); 
            std::cout << diabloText << std::endl; 
        }
        else if(diabloText[0] == 'f' && diabloText[1] == ' '){
            faceIndicesFromText.push_back(diabloText); 
            std::cout << diabloText << std::endl; 
        }
    }
    diabloOBJ.close(); 

    std::string s; 
    for(auto& v: vectorsCoordsFromText){ 
        for(auto& vl: v){
            if(vl == 'v'){ 
                continue; 
            }else if(vl == ' '){
                if(!s.empty()){
                        std::cout << s << std::endl; 
                        vectorCoordsFloat.push_back(std::stof(s));  
                        s = ""; // Clear s for the next number
                    }
            }else{
                s += vl; 
            }
        }
        std::cout << s << std::endl; 
        vectorCoordsFloat.push_back(std::stof(s)); 
        s = ""; 
    } 
    for(auto& fs: faceIndicesFromText){
        for(auto& fl : fs){
            if(fl == 'f'){
                continue;
            }else if(fl == ' '){
                if(!s.empty()){
                    std::cout << s << std::endl; 
                    faceIndicesWithSlashes.push_back(s); 
                    s = ""; 
                }
            }else{
                s += fl; 
            }
        }
        std::cout << s << std::endl; 
        faceIndicesWithSlashes.push_back(s); 
        s = ""; 
    } 

    for(auto& f: faceIndicesWithSlashes){
        for(auto& fl: f){
            if(fl == '/'){
                std::cout << s << std::endl; 
                faceIndicesInt.push_back(std::stoi(s)); 
                s = ""; 
                break;
            }else{
                s += fl; 
            }
        }
    }

    int imod = 0;
    for(auto& v: vectorCoordsFloat){
        if(imod % 3 == 0){
            vectorCoordsInt.push_back(std::round(((v + 1) / 2) * width)); 
        }else if(imod % 3 == 1){
            vectorCoordsInt.push_back(std::round(((v + 1) / 2) * height)); 
        }
        imod += 1; 
    } 

    for (int i = 0; i < faceIndicesInt.size(); i += 3) {
        int idx0 = faceIndicesInt[i] - 1;
        int idx1 = faceIndicesInt[i + 1] - 1;
        int idx2 = faceIndicesInt[i + 2] - 1;

        // Look up the X and Y screen coordinates (* 2 for X, * 2 + 1 for Y)
        int x0 = vectorCoordsInt[idx0 * 2];
        int y0 = vectorCoordsInt[idx0 * 2 + 1];

        int x1 = vectorCoordsInt[idx1 * 2];
        int y1 = vectorCoordsInt[idx1 * 2 + 1];

        int x2 = vectorCoordsInt[idx2 * 2];
        int y2 = vectorCoordsInt[idx2 * 2 + 1];

        drt::drawLine4(x0, y0, x1, y1, framebuffer, red);
        drt::drawLine4(x1, y1, x2, y2, framebuffer, red);
        drt::drawLine4(x2, y2, x0, y0, framebuffer, red);

        // triangleFill(x0, y0, x1, y1, x2, y2, framebuffer, red); 

    } 

    for(int i = 0; i < vectorCoordsInt.size(); i += 2){
        framebuffer.set(vectorCoordsInt[i], vectorCoordsInt[i + 1], white); 
    }

    drt::drawBorder(width, height, framebuffer); 

    framebuffer.write_tga_file("diablo3PoseWireFrame.tga"); 
    return 0; 
}