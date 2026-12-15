#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "color.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

class framebuffer {
    public:
        framebuffer(int width, int height)
            : width(width), height(height),
              sums(std::size_t(width) * height),
              sample_counts(std::size_t(width) * height, 0) {}

        int get_width() const { return width; }
        int get_height() const { return height; }

        void reset() {
            std::fill(sums.begin(), sums.end(), color(0, 0, 0));
            std::fill(sample_counts.begin(), sample_counts.end(), 0);
        }
        void add_sample(int x, int y, const color& sample) {
            const std::size_t i = std::size_t(y) * width + x;
            sums[i] += sample;
            ++sample_counts[i];
        }

        // Return the average
        color pixel(int x, int y) const {
            const std::size_t i = std::size_t(y) * width + x;
            if (sample_counts[i] == 0)
                return color(0,0,0);
            return sums[i] / sample_counts[i];
        }      
                // Return the average
        color pixel(int i) const {
            if (sample_counts[i] == 0)
                return color(0,0,0);
            return sums[i] / sample_counts[i];
        }     
        
    private:
        int width;
        int height;
        std::vector<color> sums;
        std::vector<std::uint32_t> sample_counts;
};

#endif