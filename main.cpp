#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image_write.h"

#include "consts.h"
#include "texture.h"
#include "raymarcher.h"
#include "utils.h"

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <filesystem>

using namespace std;

char floatToByte(double color);
bool setWallpaper(const string& file);

int main(int argc, char* argv[]) {
    srand(time(NULL));

    if (!loadSettings()) {
        cout << "Loading the settings failed! :/" << endl;
        return 1;
    }

    // Read the file arguments
    bool regenFiles = false;
    string outFile = "cloudWallpaper.png";

    for(int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (arg == "--regen" || arg == "-r") {
            regenFiles = true;
        } else if ((arg == "--out" || arg == "-o") && (i+1 < argc)) {
            outFile = argv[++i];
        } else {
            cerr << "Unknown argument: " << arg << endl;
        }
    }

    vector<char> img(IMAGE_WIDTH * IMAGE_HEIGHT * 3); // 3 chars for each pixel cus 1 char = 1 byte = 1 color channel
    
    // The binary paths
    filesystem::path APath = "ATex.bin";
    filesystem::path BPath = "BTex.bin";

    if (!filesystem::exists(APath) || !filesystem::exists(BPath)) {
        regenFiles = true;
    }
    
    // Save the files if they don't exist
    Texture t;
    if (regenFiles) {
        t = Texture(8);
        t.saveTextures();
    } else {
        t = Texture(8, "ATex.bin", "BTex.bin");
    }
    t.loadTextures();
    
    RayMarcher rm(CAM_POS);
    int startTime = time(NULL);

    #pragma omp parallel for schedule(dynamic) // use cores parallelly
    for(int y = 0; y < IMAGE_HEIGHT; y++) {
        for(int x = 0; x < IMAGE_WIDTH; x++) {
            int index = 3 * ((y * IMAGE_WIDTH) + x);

            double u = 2 * ((double)x / IMAGE_WIDTH) - 1.0;
            double v = -2 * ((double)y / IMAGE_HEIGHT) + 1.0; // 1..-1 for top to bottom

            vec3 camRight = normalize(cross(CAM_FORWARD, vec3{0, 0, 1}));
            vec3 camUp = normalize(cross(camRight, CAM_FORWARD));

            vec3 pixelDir = CAM_FORWARD;
            pixelDir.x += camRight.x * u + camUp.x * v;
            pixelDir.y += camRight.y * u + camUp.y * v;
            pixelDir.z += camRight.z * u + camUp.z * v;

            double T = rm.march(pixelDir, t);
            // cout << T << " ";
            // double T = exp(-SIGMA * opticalDepth); // The "thicker" the clouds the less light can go thru

            vec3 sky = {0.45, 0.65, 0.90};
            vec3 cloud = {1.0, 1.0, 1.0};
            // vec3 shade = {0.2, 0.2, 0.2};

            double r = sky.x * (1-T) + cloud.x * T; // lerp
            double g = sky.y * (1-T) + cloud.y * T;
            double b = sky.z * (1-T) + cloud.z * T;

            img.at(index + 0) = floatToByte(r);
            img.at(index + 1) = floatToByte(g);
            img.at(index + 2) = floatToByte(b); 
        }
        if ((y+1) % 10 == 0) 
        cout << "Row #" << y+1 << " completed at " << time(NULL) - startTime << "s!" << endl;
    }

    string filePath = (string)("") + outFile;

    stbi_write_png(filePath.c_str(), IMAGE_WIDTH, IMAGE_HEIGHT, 3, img.data(), IMAGE_WIDTH * 3);

    return 0;
}

char floatToByte(double color) {
    double value = color;
    if(color > 1.0) value = 1.0;
    if(color < 0.0) value = 0.0;

    // value = pow(value, 1.0/2.2); // Something abt gamma to convert diff brightnesses

    char byte = (char)(value * 255.0 + 0.5); // 254.6 -> +0.5 -> 255.1 -> truncated to -> 255

    return byte;
}
