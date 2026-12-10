for file in *.cpp; do
	g++ -std=c++20 -O3 -DNDEBUG -flto -c "$file" -I ../include -DPUPPET_PUBLISH -o "${file%.cpp}.o"
done
gcc -I ../include -c glad.c -o glad.o
ar rcs libPuppet.a *.o
