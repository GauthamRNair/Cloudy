#ifndef TEXTURE_H
#define TEXTURE_H

#include "perlin-worley.h"
#include "worley.h"
#include <string>
#include <vector>

using namespace std;

class Texture {
    public:
        Texture();
        Texture(int N);
        Texture(int N, string fTextureA, string fTextureB);

        double sample(double x, double y, double z, double coverage);

        void saveTextures();
        void loadTextures();
        double sampleTexture(vector<vector<vector<double>>>& texture, double x, double y, double z);

    private:
        // Based on the 2015 Horizon talk I'm going to sort the textures like them
        // 3dTexture1 will be textureA1, textureA2, textureA3, textureA4 (1 Perlin-Worley and 3 Layered Worley textures)
        // 3dTexture2 will be textureB1, textureB2, textureB3 (3 Worley textures)
        // 2dTexture is 3 curl textures? idk if ill implement it
        
        // The actual noise calculators, hopefully only used when creating/saving the binaries in the future
        PerlinWorley textureA1;
        LayeredWorley textureA2, textureA3, textureA4;

        Worley textureB1, textureB2, textureB3;

        int N;

        // Pre-generated files for (hopefully) a more optimized cloud texture generation
        string fTextureA;
        string fTextureB;

        // Vectors that the file data loads into.
        vector<vector<vector<double>>> vecA1, vecA2, vecA3, vecA4;
        vector<vector<vector<double>>> vecB1, vecB2, vecB3;

};

#endif