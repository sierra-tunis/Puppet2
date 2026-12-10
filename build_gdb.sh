for file in *.cpp; do
	g++ -g -O3 -DNDEBUG -flto -std=c++20 -c "$file" -I ../include -DPUPPET_PUBLISH -o "${file%.cpp}.o"
done
gcc -I ../include -c glad.c -o glad.o
ar rcs libPuppet.a *.o
