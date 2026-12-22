#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image_write.h"

#include "consts.h"
#include "texture.h"

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    srand(0);

    Texture T;
    T.saveTextures();
    T.loadTextures();

    // A textures
    vector<char> imgA1(A_SIZE * A_SIZE);
    vector<char> imgA2(A_SIZE * A_SIZE);
    vector<char> imgA3(A_SIZE * A_SIZE);
    vector<char> imgA4(A_SIZE * A_SIZE);

    ifstream A;
    A.open("ATex.bin", ios::binary);

    for(int y = 0; y < A_SIZE; y++) {
        for(int x = 0; x < A_SIZE; x++) {
            int index = (y * A_SIZE) + (x * A_SIZE * A_SIZE); // z is "set" to 0
            
            A.seekg(index*4 + 2); // +2 to skip the metadata
            unsigned char v1 = A.get();
            unsigned char v2 = A.get();
            unsigned char v3 = A.get();
            unsigned char v4 = A.get();

            imgA1.at((y * A_SIZE) + x) = v1;
            imgA2.at((y * A_SIZE) + x) = v2;
            imgA3.at((y * A_SIZE) + x) = v3;
            imgA4.at((y * A_SIZE) + x) = v4;
        }
    }
    stbi_write_png("Previews/A1Preview.png", A_SIZE, A_SIZE, 1, imgA1.data(), A_SIZE);
    cout << "A1Preview Saved." << endl;
    stbi_write_png("Previews/A2Preview.png", A_SIZE, A_SIZE, 1, imgA2.data(), A_SIZE);
    cout << "A2Preview Saved." << endl;
    stbi_write_png("Previews/A3Preview.png", A_SIZE, A_SIZE, 1, imgA3.data(), A_SIZE);
    cout << "A3Preview Saved." << endl;
    stbi_write_png("Previews/A4Preview.png", A_SIZE, A_SIZE, 1, imgA4.data(), A_SIZE);
    cout << "A4Preview Saved." << endl;

    // B textures
    vector<char> imgB1(B_SIZE * B_SIZE);
    vector<char> imgB2(B_SIZE * B_SIZE);
    vector<char> imgB3(B_SIZE * B_SIZE);

    ifstream B;
    B.open("BTex.bin", ios::binary);

    for(int y = 0; y < B_SIZE; y++) {
        for(int x = 0; x < B_SIZE; x++) {
            int index = (y * B_SIZE) + (x * B_SIZE * B_SIZE);
            
            B.seekg(index*3 + 2); // +2 to skip the metadata
            unsigned char v1 = B.get();
            unsigned char v2 = B.get();
            unsigned char v3 = B.get();

            imgB1.at((y * B_SIZE) + x) = v1;
            imgB2.at((y * B_SIZE) + x) = v2;
            imgB3.at((y * B_SIZE) + x) = v3;
        }
    }
    stbi_write_png("Previews/B1Preview.png", B_SIZE, B_SIZE, 1, imgB1.data(), B_SIZE);
    cout << "B1Preview Saved." << endl;
    stbi_write_png("Previews/B2Preview.png", B_SIZE, B_SIZE, 1, imgB2.data(), B_SIZE);
    cout << "B2Preview Saved." << endl;
    stbi_write_png("Previews/B3Preview.png", B_SIZE, B_SIZE, 1, imgB3.data(), B_SIZE);
    cout << "B3Preview Saved." << endl;

    // Density preview
    int previewSize = 256;
    vector<char> imgDensity(previewSize * previewSize);

    for(int y = 0; y < previewSize; y++) {
        for(int x = 0; x < previewSize; x++) {
            int index = (y * previewSize) + x;
            
            double v = T.sample((double)x / previewSize / SHAPE_SCALE, (double)y / previewSize / SHAPE_SCALE, (LAYER_BOTTOM + LAYER_TOP) / 2.0, COVERAGE);

            imgDensity.at(index) = (char)(255.0 * (v / COVERAGE));
        }
    }
    stbi_write_png("Previews/DensityPreview.png", previewSize, previewSize, 1, imgDensity.data(), previewSize);
    cout << "DensityPreview Saved." << endl;
    
    return 0;
}
