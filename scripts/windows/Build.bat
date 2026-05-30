cd ../..
mkdir build
dotnet build src/cs
cmake -S . -B build -G "Visual Studio 17 2022"
msbuild build/Project17.sln /p:Configuration=Release
pause