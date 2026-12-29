#include <cstring>
#include "remake.cpp"
using namespace remake;
int main(int n, char** a) { for (int i = 1; i < n; ++i) { std::string k = a[i]; const bool al = k == "signd" || k == "banner" || k == "wall_anim"; FILE* f = fopen(("/tmp/new/" + k + ".raw").c_str(), "rb"); if (!f) { printf("%s missing\n", a[i]); continue; } int h[2]; fread(h, 4, 2, f); Image m; m.w = h[0]; m.h = h[1]; m.p.resize((size_t)m.w * m.h * 4); fread(m.p.data(), 1, m.p.size(), f); fclose(f); Picture p = Finish(std::move(m), al); f = fopen(("/tmp/tex/" + k + ".pst").c_str(), "wb"); Save(f, p); fclose(f); printf("%s %dx%d %zu\n", a[i], h[0], h[1], p.data.size()); } }
