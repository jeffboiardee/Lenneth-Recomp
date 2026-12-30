#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace valkyrie::audio {

// Plays a stereo source `speed` times as fast at its own pitch (WSOLA): 15 ms pieces are cross-faded, each taken near
// where the faster clock has got to, at the offset that best matches the sound it follows on from. Speed 1 passes the
// source through, and the speed may change at any sample.
class TimeStretch {
public:
    void reset() {
        in_.clear();
        out_.clear();
        tail_.clear();
        out_pos_ = 0;
        stretching_ = false;
    }

    // The next frame at the source's sample rate. pull(left, right) reads the source, false at its end.
    template <class Pull>
    bool next(double speed, int rate, Pull &&pull, float &left, float &right) {
        if (out_pos_ >= out_.size()) {
            out_.clear();
            out_pos_ = 0;
            if (speed > 1.001) {
                synthesize(speed, rate, pull);
            } else if (stretching_) {
                finish();
            }
        }
        if (out_pos_ < out_.size()) {
            left = out_[out_pos_].l;
            right = out_[out_pos_].r;
            ++out_pos_;
            return true;
        }
        return pull(left, right);
    }

private:
    struct Frame {
        float l, r;
    };

    // Reads the source until `count` frames are buffered; false if it ends first.
    template <class Pull>
    bool fill(std::size_t count, Pull &&pull) {
        while (in_.size() < count) {
            Frame f;
            if (!pull(f.l, f.r)) return false;
            in_.push_back(f);
        }
        return true;
    }

    // Back to plain playing: what follows the last piece, then the rest of what was read ahead.
    void finish() {
        out_ = tail_;
        out_.insert(out_.end(), in_.begin() + static_cast<long>(resume_), in_.end());
        in_.clear();
        tail_.clear();
        stretching_ = false;
    }

    template <class Pull>
    void synthesize(double speed, int rate, Pull &&pull) {
        if (!stretching_) {
            hop_ = static_cast<std::size_t>(std::max(64, rate * 15 / 1000));
            in_.clear();
            if (!fill(hop_, pull)) {  // too short to stretch
                out_ = in_;
                in_.clear();
                return;
            }
            tail_ = in_;
            resume_ = hop_;
            nominal_ = 0.0;
            stretching_ = true;
        }
        const std::size_t search = hop_ / 2;
        const std::size_t at = static_cast<std::size_t>(nominal_);
        if (!fill(at + search + 2 * hop_, pull)) {
            finish();
            return;
        }
        std::size_t best = at;
        float best_score = -1e30f;
        for (std::size_t d = at > search ? at - search : 0; d <= at + search; d += 2) {
            float dot = 0.0f, energy = 1e-9f;
            for (std::size_t i = 0; i < hop_; i += 2) {
                const float s = in_[d + i].l + in_[d + i].r;
                dot += s * (tail_[i].l + tail_[i].r);
                energy += s * s;
            }
            const float score = dot / std::sqrt(energy);
            if (score > best_score) {
                best_score = score;
                best = d;
            }
        }
        out_.resize(hop_);
        for (std::size_t i = 0; i < hop_; ++i) {
            const float w = (static_cast<float>(i) + 0.5f) / static_cast<float>(hop_);
            out_[i] = {tail_[i].l + (in_[best + i].l - tail_[i].l) * w, tail_[i].r + (in_[best + i].r - tail_[i].r) * w};
        }
        tail_.assign(in_.begin() + static_cast<long>(best + hop_), in_.begin() + static_cast<long>(best + 2 * hop_));
        resume_ = best + 2 * hop_;
        nominal_ += static_cast<double>(hop_) * speed;
        // Drop what neither the next search nor finish() can need.
        const std::size_t keep_from = static_cast<std::size_t>(std::max(0.0, nominal_ - static_cast<double>(search)));
        const std::size_t drop = std::min(keep_from, resume_);
        in_.erase(in_.begin(), in_.begin() + static_cast<long>(drop));
        resume_ -= drop;
        nominal_ -= static_cast<double>(drop);
    }

    std::vector<Frame> in_, out_, tail_;
    std::size_t out_pos_ = 0, hop_ = 0, resume_ = 0;
    double nominal_ = 0.0;
    bool stretching_ = false;
};

}  // namespace valkyrie::audio
