#pragma once

#include "track.h"

#include <cstddef>
#include <deque>
#include <list>
#include <optional>
#include <string>
#include <vector>

class MusicManager {
public:
    using Playlist = std::vector<Track>;
    using PlayQueue = std::deque<Track>;
    using History = std::list<Track>;

    MusicManager(std::size_t history_limit, std::size_t save_every,
                 std::string history_file = "history.txt");

    void AddTrackToPlaylist(const Track& track);
    void RemoveTrackFromPlaylist(std::size_t index);
    void PlayTrack(std::size_t index);
    void SkipForward(std::size_t count);
    void SkipBackward(std::size_t count);
    void SwapTracks(std::size_t first, std::size_t second);

    std::size_t PlaylistSize() const noexcept;
    const Playlist& GetPlaylist() const noexcept;
    bool HasCurrentTrack() const noexcept;
    const Track& CurrentTrack() const;

    void AddToQueueFront(const Track& track);
    void AddToQueueBack(const Track& track);
    std::optional<Track> PlayNextFromQueue();
    std::size_t QueueSize() const noexcept;
    const PlayQueue& GetQueue() const noexcept;

    void RemoveFromHistory(int track_id);
    void RemoveFromHistoryByTitle(const std::string& title);
    void SaveHistory();

    std::size_t HistorySize() const noexcept;
    const History& GetHistory() const noexcept;
    std::size_t HistoryLimit() const noexcept;
    std::size_t SaveEvery() const noexcept;
    std::size_t AdditionsSinceSave() const noexcept;
    const std::string& HistoryFile() const noexcept;

private:
    void RecordInHistory(const Track& track);
    void WriteHistory() const;

    Playlist playlist_;
    PlayQueue queue_;
    History history_;
    std::size_t history_limit_;
    std::size_t save_every_;
    std::size_t additions_since_save_;
    std::string history_file_;
    std::size_t current_index_;
    bool has_current_;
};
