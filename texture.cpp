#include "texture.h"
#include "consts.h"
#include <fstream>
#include <iostream>
#include <cmath>

using namespace std;

Texture::Texture() : Texture(8) {}

Texture::Texture(int N) : 
    N(N), 
    fTextureA("ATex.bin"),
    fTextureB("BTex.bin"), 
    textureA1(N), textureA2(N), textureA3(N*2), textureA4(N*4), 
    textureB1(N/4), textureB2(N/2), textureB3(N)
    {

    // Resize the vectors to be 0.0 for A_SIZE x A_SIZE x A_SIZE
    vecA1.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA2.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA3.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA4.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));

    // Resize the vectors to be 0.0 for B_SIZE x B_SIZE x B_SIZE
    vecB1.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));
    vecB2.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));
    vecB3.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));
}

Texture::Texture(int N, string fTextureA, string fTextureB) :
        N(N), 
        fTextureA(fTextureA),
        fTextureB(fTextureB)
{
    // Resize the vectors to be 0.0 for A_SIZE x A_SIZE x A_SIZE
    vecA1.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA2.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA3.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));
    vecA4.resize(A_SIZE, vector<vector<double>>(A_SIZE, vector<double>(A_SIZE, 0.0)));

    // Resize the vectors to be 0.0 for B_SIZE x B_SIZE x B_SIZE
    vecB1.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));
    vecB2.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));
    vecB3.resize(B_SIZE, vector<vector<double>>(B_SIZE, vector<double>(B_SIZE, 0.0)));            
}

// Samples the cloud density at x, y, z
double Texture::sample(double x, double y, double z, double coverage) {
    if(coverage <= 0.0) return 0; // Edge case to avoid any divide by zeroes js in case 
    if((z < LAYER_BOTTOM) || (z > LAYER_TOP)) return 0; // No clouds outside the cloud layer's range

    // Scale the 3d world pos to noise scale pos
    double sx = x*SHAPE_SCALE;
    double sy = y*SHAPE_SCALE;
    double sz = z*SHAPE_SCALE;

    // Combine all the layered worley into one
    double newFBm = (0.625 * sampleTexture(vecA2, sx, sy, sz)) + (0.25 * sampleTexture(vecA3, sx, sy, sz)) + (0.125 * sampleTexture(vecA4, sx, sy, sz));
    
    // cout << "HELLO0" << endl;

    double baseValue = sampleTexture(vecA1, sx, sy, sz) + (1 - newFBm); // Add the fBm in a weird way
    baseValue /= (2 - newFBm); // Scale it back down to 0-1
    // cout << "HELLO1" << endl;
    baseValue = (baseValue - (1 - coverage)) / (1 - (1 - coverage)); // Everything from (1 - coverage) to 1 will be mapped to 0 to 1 (higher coverage means more clouds)
    if (baseValue < 0) baseValue = 0; // clamp the negatives
    baseValue *= coverage; // For the leftover stuff, scale it to match the density of the coverage

    if(baseValue <= 0.0) return 0.0;

    // Get a scaled up pos to pull from the noise (remember that it tiles infinitly)
    // So basically from the perspective to these positions the noise is act rly smal
    double detailX = sx * DETAIL_SCALE;
    double detailY = sy * DETAIL_SCALE;
    double detailZ = sz * DETAIL_SCALE;

    // Pull and combine the detailed noise 
    // double detailFBm = (0.625 * textureB1.noise(detailX, detailY, detailZ)) + 
    //                     (0.25 * textureB2.noise(detailX, detailY, detailZ)) + 
    //                     (0.125 * textureB3.noise(detailX, detailY, detailZ));
    double detailFBm = (0.625 * sampleTexture(vecB1, detailX, detailY, detailZ)) + 
                        (0.25 * sampleTexture(vecB2, detailX, detailY, detailZ)) + 
                        (0.125 * sampleTexture(vecB3, detailX, detailY, detailZ));

    // detailFBm = 0;

    // I'll map the z to 0-1 from between LAYER_BOTTOM and LAYER_TOP
    double h = (z - LAYER_BOTTOM) / (LAYER_TOP - LAYER_BOTTOM);

    double t = h*10; // Scale for the lerp math later on
    if(t > 1.0) t = 1.0; // clamp

    double detailValue = detailFBm + ((1 - detailFBm) - detailFBm) * t; // Some math idk for the detail to depend on the height

    double finalDensity = (baseValue - detailValue*EROSION_STRENGTH) / (1 - detailValue*EROSION_STRENGTH); // Maps baseValue to detailValue*erosion_strngth to 1
    if(finalDensity < 0) finalDensity = 0; // clamp
    if(finalDensity > 1) finalDensity = 1;

    return finalDensity;
}

void Texture::saveTextures() {
    // Save all textures for future runs of the program. Testing with low res
    ofstream A; // A1-A4
    ofstream B; // B1-B3

    // Metadata/header format
    // SIZE(8), NUMCHANNELS(8)
    // Each pixel if NUMCHANNELS was 3:
    // VALUE(8), VALUE(8), VALUE(8)
    // Since theyre in 8 bits, I will store them as an int, so I'll multiply all doubles(which range 0-1) by 255

    // Texture A
    A.open(fTextureA, ios::binary);
    if(!A.is_open()) {
        cout << "ATex.bin failed to open for writing!" << endl;
        return;
    }

    A << (unsigned char)A_SIZE << (unsigned char)4;

    for(int i = 0; i < A_SIZE; i++) {
        for(int j = 0; j < A_SIZE; j++) {
            for(int k = 0; k < A_SIZE; k++) {
                double noisePosX = (double)i / A_SIZE;
                double noisePosY = (double)j / A_SIZE;
                double noisePosZ = (double)k / A_SIZE;

                unsigned char valA1 = 255 * textureA1.noise(noisePosX, noisePosY, noisePosZ);
                unsigned char valA2 = 255 * textureA2.noise(noisePosX, noisePosY, noisePosZ);
                unsigned char valA3 = 255 * textureA3.noise(noisePosX, noisePosY, noisePosZ);
                unsigned char valA4 = 255 * textureA4.noise(noisePosX, noisePosY, noisePosZ);

                A << valA1 << valA2 << valA3 << valA4;
            }
        }
    }

    A.close();

    // Texture B
    B.open(fTextureB, ios::binary);
    if(!B.is_open()) {
        cout << "BTex.bin failed to open for writing!" << endl;
        return;
    }

    B << (unsigned char)B_SIZE << (unsigned char)3;

    for(int i = 0; i < B_SIZE; i++) {
        for(int j = 0; j < B_SIZE; j++) {
            for(int k = 0; k < B_SIZE; k++) {
                double noisePosX = (double)i / B_SIZE;
                double noisePosY = (double)j / B_SIZE;
                double noisePosZ = (double)k / B_SIZE;

                unsigned char valB1 = 255 * textureB1.noise(noisePosX, noisePosY, noisePosZ);
                unsigned char valB2 = 255 * textureB2.noise(noisePosX, noisePosY, noisePosZ);
                unsigned char valB3 = 255 * textureB3.noise(noisePosX, noisePosY, noisePosZ);

                B << valB1 << valB2 << valB3;
            }
        }
    }

    B.close();

    cout << "FINISHED TEXTURE SAVE!" << endl;
}

void Texture::loadTextures() {
    // Load all textures into 3d vectors
    ifstream A; // A1-A4
    ifstream B; // B1-B3

    // Metadata/header format
    // SIZE(8), NUMCHANNELS(8)
    // Each pixel if NUMCHANNELS was 3:
    // VALUE(8), VALUE(8), VALUE(8)
    // Since theyre in 8 bits, I will store them as an int, so I'll multiply all doubles(which range 0-1) by 255

    // Texture A
    A.open(fTextureA, ios::binary);
    if(!A.is_open()) {
        cout << "ATex.bin failed to open for reading!" << endl;
        return;
    }

    A.get(); A.get(); // skip the metadata, idk why i added it (maybe support for using multiple diff bins?)

    for(int i = 0; i < A_SIZE; i++) {
        for(int j = 0; j < A_SIZE; j++) {
            for(int k = 0; k < A_SIZE; k++) {
                unsigned char valA1 = (unsigned char)A.get();
                unsigned char valA2 = (unsigned char)A.get();
                unsigned char valA3 = (unsigned char)A.get();
                unsigned char valA4 = (unsigned char)A.get();

                vecA1[i][j][k] = valA1 / 255.0;
                vecA2[i][j][k] = valA2 / 255.0;
                vecA3[i][j][k] = valA3 / 255.0;
                vecA4[i][j][k] = valA4 / 255.0;
            }
        }
    }

    A.close();

    // Texture B
    B.open(fTextureB, ios::binary);
    if(!B.is_open()) {
        cout << "BTex.bin failed to open for reading!" << endl;
        return;
    }

    B.get(); B.get();

    for(int i = 0; i < B_SIZE; i++) {
        for(int j = 0; j < B_SIZE; j++) {
            for(int k = 0; k < B_SIZE; k++) {
                unsigned char valB1 = (unsigned char)B.get();
                unsigned char valB2 = (unsigned char)B.get();
                unsigned char valB3 = (unsigned char)B.get();

                vecB1[i][j][k] = valB1 / 255.0;
                vecB2[i][j][k] = valB2 / 255.0;
                vecB3[i][j][k] = valB3 / 255.0;
            }
        }
    }

    B.close();

    cout << "FINISHED TEXTURE LOAD!" << endl;
}

double Texture::sampleTexture(vector<vector<vector<double>>>& texture, double x, double y, double z) {
    // ifstream T;
    // T.open(texture, ios::binary);
    
    // unsigned char size = (unsigned char)T.get();
    // unsigned char channels = (unsigned char)T.get();


    // int i = x * size;
    // int j = y * size;
    // int k = z * size;

    // // add 2 to skip the metadata
    // uint64_t index = 2 + (((long long)i * size * size + j * size + k) * channels + c);
    // T.seekg(index);
    // unsigned char byteVal = (unsigned char)T.get();

    // double value = byteVal / 255.0;

    int size = texture.size(); // size of one dimension should be the same for each direction
    // cout << "SIZE: " << size << endl;
    int i = (int)floor(x * size) % size;
    int j = (int)floor(y * size) % size;
    int k = (int)floor(z * size) % size;

    // I forgot abt negative values

    i = (i + size) % size;
    j = (j + size) % size;
    k = (k + size) % size;

    double value = texture[i][j][k];

    return value;
}