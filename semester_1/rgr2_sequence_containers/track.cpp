#include "track.h"

#include <cstddef>
#include <utility>

int Track::next_id_ = 1;

Track::Track(std::string title, Singers singers, int duration)
    : id_(next_id_++),
      title_(std::move(title)),
      singers_(std::move(singers)),
      duration_(duration) {
}

int Track::Id() const noexcept {
    return id_;
}

const std::string& Track::Title() const noexcept {
    return title_;
}

const Track::Singers& Track::GetSingers() const noexcept {
    return singers_;
}

int Track::Duration() const noexcept {
    return duration_;
}

std::string Track::ToString() const {
    std::string result = std::to_string(id_) + " | " + title_ + " | ";
    for (std::size_t i = 0; i < singers_.size(); ++i) {
        if (i != 0) {
            result += ", ";
        }
        result += singers_[i];
    }
    result += " | " + std::to_string(duration_) + "s";
    return result;
}

bool Track::operator==(const Track& other) const noexcept {
    return id_ == other.id_;
}

bool Track::operator!=(const Track& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Track& track) {
    return os << track.ToString();
}
