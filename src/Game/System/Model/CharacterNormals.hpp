#pragma once

#pragma push_macro("new")
#undef new
#include <algorithm>
#include <cmath>
#include <cstring>
#pragma pop_macro("new")

namespace CharacterNormals
{
    inline float Dot(const RwV3d& a, const RwV3d& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    // Exported UV islands can have different lighting at identical positions.
    // Only reconcile a whole group when its skin binding is identical and
    // every pair is within 22 degrees. Keep intentional creases and ink edges.
    inline int Repair(int count, const RwV3d* positions, const RwTexCoords* uv,
                      const RwUInt32* indices, const RwMatrixWeights* weights,
                      RwV3d* normals, int* order)
    {
        auto compare = [&](int a, int b) {
            int d = std::memcmp(&positions[a], &positions[b], sizeof(RwV3d));
            if (!d)
                d = std::memcmp(&indices[a], &indices[b], sizeof(RwUInt32));
            if (!d)
                d = std::memcmp(&weights[a], &weights[b], sizeof(RwMatrixWeights));
            return d;
        };
        for (int i = 0; i < count; ++i)
            order[i] = i;
        std::sort(order, order + count, [&](int a, int b) {
            const int d = compare(a, b);
            return d < 0 || (!d && a < b);
        });

        int changed = 0;
        for (int start = 0, end; start < count; start = end)
        {
            const int first = order[start];
            end = start + 1;
            while (end < count && !compare(first, order[end]))
                ++end;
            if (end - start < 2 || end - start > 16)
                continue;

            bool split = false, mismatch = false, smooth = true;
            RwV3d sum = {};
            for (int i = start; i < end && smooth; ++i)
            {
                const int v = order[i];
                const RwV3d& n = normals[v];
                const float length2 = Dot(n, n);
                if (!(length2 >= 0.999f && length2 <= 1.001f))
                {
                    smooth = false;
                    break;
                }
                split |= uv[v].u != uv[first].u || uv[v].v != uv[first].v;
                for (int j = start; j < i; ++j)
                {
                    const float cosine = Dot(n, normals[order[j]]);
                    smooth &= cosine >= 0.928f;
                    mismatch |= cosine < 0.9999f;
                }
                sum.x += n.x;
                sum.y += n.y;
                sum.z += n.z;
            }
            if (smooth && split && mismatch)
            {
                const float scale = 1.0f / std::sqrt(Dot(sum, sum));
                const RwV3d shared = { sum.x * scale, sum.y * scale, sum.z * scale };
                for (int i = start; i < end; ++i)
                    normals[order[i]] = shared;
                changed += end - start;
            }
        }
        return changed;
    }
}
