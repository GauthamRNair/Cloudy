cloudy.exe: main.cpp perlin.o worley.o perlin-worley.o utils.o texture.o raymarcher.o consts.h
	g++ main.cpp perlin.o worley.o perlin-worley.o utils.o texture.o raymarcher.o -static -flto -fopenmp -O2 -Wall -o cloudy.exe

utils.o: utils.cpp
	g++ -c -O2 -flto utils.cpp

perlin.o: perlin.cpp consts.h
	g++ -c -O2 -flto perlin.cpp

worley.o: worley.cpp
	g++ -c -O2 -flto worley.cpp

perlin-worley.o: perlin-worley.cpp
	g++ -c -O2 -flto perlin-worley.cpp

texture.o: texture.cpp consts.h
	g++ -c -O2 -flto texture.cpp

raymarcher.o: raymarcher.cpp consts.h utils.h
	g++ -c -O2 -flto raymarcher.cpp

.PHONY: preview

# Weird ahh formatting to run this without warnings/errors
clean:
	del /Q cloudy.exe preview.exe *.o 2>nul 

preview: preview.cpp texture.o perlin-worley.o perlin.o worley.o utils.o
	g++ preview.cpp texture.o perlin-worley.o perlin.o worley.o utils.o -O2 -o preview.exe