// 0x00e4e660: fluid particle pair force accumulation (pressure + viscosity from neighbour cells).
#include <math.h>
extern "C" float g_015a7b8c; // minimum squared distance
extern "C" float g_015a7b94; // maximum squared distance
static float g_016b39d4;
static float s_viscosity = 0.03f; // pressure scale
extern "C" float g_016b39d8; // viscosity scale

struct FluidCellEntry {
    float pos[3];
    float vel[3];
    int pad;
    int index;
};

struct FluidSystem {
    int header;
    float pos[1500][3];
    float vel[1500][3];
    float pad0[1500][3];
    float force[1500][3];
    float pad1[4500];
    float mass[1500];
    float density[1500];
    char pad2[18012];
    char partition[1];
};

extern "C" int SP_sPositionToCellIndex(float* pos);             // 0x00e4dc90
extern "C" int SP_sCellIndexGetNeighbors(int cell, int* out);   // 0x00e4e230

// Same-TU stand-in for 0x00e4e340 so cl gives it the original's register convention.
static __declspec(noinline) int sPartitionGetNeighbors(int* table, float* pos, FluidCellEntry** cells, int* counts)
{
    int cell = SP_sPositionToCellIndex(pos);
    if (cell == -1)
        return 0;
    int neighbours[9];
    int count = SP_sCellIndexGetNeighbors(cell, neighbours);
    for (int k = 0; k < count; ++k) {
        int n = neighbours[k];
        cells[k] = (FluidCellEntry*)((char*)table + 0x4b0 + n * 256);
        counts[k] = table[n];
    }
    return count;
}

// @ 0x00e4e660
extern "C" void __cdecl FUN_00e4e660(FluidSystem* sys, int i)
{
    float* p = sys->pos[i];
    float* v0 = sys->vel[i];
    float* f = sys->force[i];
    struct { int counts[9]; FluidCellEntry* cells[9]; } nb;
    float myDensity = sys->density[i];
    int n = sPartitionGetNeighbors((int*)sys->partition, p, nb.cells, nb.counts);
    for (int c = 0; c < n; ++c) {
        FluidCellEntry* list = nb.cells[c];
        FluidCellEntry* e = list;
        for (int k = 0; k < nb.counts[c]; ++k, ++e) {
            const float* ep = e->pos;
            const float* ev = e->vel;
            {
                float dx = p[0] - list[k].pos[0];
                float dy = p[1] - ep[1];
                float dz = p[2] - ep[2];
                float d2 = dz * dz + dy * dy + dx * dx;
                if (!(d2 > g_015a7b94) && !(g_015a7b8c > d2)) {
                    int j = e->index;
                    float dist = (float)sqrt(d2);
                    float q = 1.0f - dist;
                    float s = (sys->density[j] + myDensity) * (sys->mass[j] / dist) * g_016b39d4 * q * q * 0.5f;
                    float v = s_viscosity * g_016b39d8;
                    f[0] += (list[k].pos[0] - p[0]) * s;
                    f[1] += (ep[1] - p[1]) * s;
                    f[2] += (ep[2] - p[2]) * s;
                    f[0] += (ev[0] - v0[0]) * v;
                    f[1] += (ev[1] - v0[1]) * v;
                    f[2] += (ev[2] - v0[2]) * v;
                }
            }
        }
    }
    f[0] *= sys->mass[i];
    f[1] *= sys->mass[i];
    f[2] *= sys->mass[i];
}
