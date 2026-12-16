#pragma once

#include <ostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Track {
public:
    using Singers = std::vector<std::string>;

    Track(std::string title, Singers singers, int duration);

    template <typename Singer, typename = std::enable_if_t<std::is_constructible_v<std::string, Singer> >>
    Track(std::string title, Singer singer, int duration) : Track(std::move(title), Singers{std::string(std::move(singer))}, duration) {
    }

    int Id() const noexcept;
    const std::string& Title() const noexcept;
    const Singers& GetSingers() const noexcept;
    int Duration() const noexcept;

    std::string ToString() const;

    bool operator==(const Track& other) const noexcept;
    bool operator!=(const Track& other) const noexcept;

private:
    int id_;
    std::string title_;
    Singers singers_;
    int duration_;

    static int next_id_;
};

std::ostream& operator<<(std::ostream& os, const Track& track);
