#include "music_manager.h"

#include <fstream>
#include <stdexcept>
#include <utility>

MusicManager::MusicManager(std::size_t history_limit, std::size_t save_every,
                           std::string history_file)
    : history_limit_(history_limit),
      save_every_(save_every),
      additions_since_save_(0),
      history_file_(std::move(history_file)),
      current_index_(0),
      has_current_(false) {
}

void MusicManager::AddTrackToPlaylist(const Track& track) {
    playlist_.push_back(track);
}

void MusicManager::RemoveTrackFromPlaylist(std::size_t index) {
    if (index >= playlist_.size()) {
        throw std::out_of_range("playlist index out of range");
    }

    playlist_.erase(playlist_.begin() + static_cast<std::ptrdiff_t>(index));
    if (playlist_.empty()) {
        has_current_ = false;
        current_index_ = 0;
        return;
    }

    if (has_current_) {
        if (index < current_index_) {
            --current_index_;
        } else if (index == current_index_ && current_index_ >= playlist_.size()) {
            current_index_ = playlist_.size() - 1;
        }
    }
}

void MusicManager::PlayTrack(std::size_t index) {
    if (index >= playlist_.size()) {
        throw std::out_of_range("playlist index out of range");
    }

    current_index_ = index;
    has_current_ = true;
    RecordInHistory(playlist_[current_index_]);
}

void MusicManager::SkipForward(std::size_t count) {
    if (playlist_.empty()) {
        return;
    }

    const std::size_t last = playlist_.size() - 1;
    if (!has_current_) {
        current_index_ = 0;
    } else if (count > last - current_index_) {
        current_index_ = last;
    } else {
        current_index_ += count;
    }
    has_current_ = true;
    RecordInHistory(playlist_[current_index_]);
}

void MusicManager::SkipBackward(std::size_t count) {
    if (playlist_.empty()) {
        return;
    }

    if (!has_current_) {
        current_index_ = 0;
    } else if (count > current_index_) {
        current_index_ = 0;
    } else {
        current_index_ -= count;
    }
    has_current_ = true;
    RecordInHistory(playlist_[current_index_]);
}

void MusicManager::SwapTracks(std::size_t first, std::size_t second) {
    if (first >= playlist_.size() || second >= playlist_.size()) {
        throw std::out_of_range("playlist index out of range");
    }

    std::swap(playlist_[first], playlist_[second]);
    if (has_current_) {
        if (current_index_ == first) {
            current_index_ = second;
        } else if (current_index_ == second) {
            current_index_ = first;
        }
    }
}

std::size_t MusicManager::PlaylistSize() const noexcept {
    return playlist_.size();
}

const MusicManager::Playlist& MusicManager::GetPlaylist() const noexcept {
    return playlist_;
}

bool MusicManager::HasCurrentTrack() const noexcept {
    return has_current_;
}

const Track& MusicManager::CurrentTrack() const {
    if (!has_current_) {
        throw std::out_of_range("no current track");
    }
    return playlist_[current_index_];
}

void MusicManager::AddToQueueFront(const Track& track) {
    queue_.push_front(track);
}

void MusicManager::AddToQueueBack(const Track& track) {
    queue_.push_back(track);
}

std::optional<Track> MusicManager::PlayNextFromQueue() {
    if (queue_.empty()) {
        return std::nullopt;
    }

    Track track = queue_.front();
    queue_.pop_front();
    RecordInHistory(track);
    return track;
}

std::size_t MusicManager::QueueSize() const noexcept {
    return queue_.size();
}

const MusicManager::PlayQueue& MusicManager::GetQueue() const noexcept {
    return queue_;
}

void MusicManager::RemoveFromHistory(int track_id) {
    history_.remove_if([track_id](const Track& track) { return track.Id() == track_id; });
    WriteHistory();
}

void MusicManager::RemoveFromHistoryByTitle(const std::string& title) {
    history_.remove_if([&title](const Track& track) { return track.Title() == title; });
    WriteHistory();
}

void MusicManager::SaveHistory() {
    WriteHistory();
    additions_since_save_ = 0;
}

std::size_t MusicManager::HistorySize() const noexcept {
    return history_.size();
}

const MusicManager::History& MusicManager::GetHistory() const noexcept {
    return history_;
}

std::size_t MusicManager::HistoryLimit() const noexcept {
    return history_limit_;
}

std::size_t MusicManager::SaveEvery() const noexcept {
    return save_every_;
}

std::size_t MusicManager::AdditionsSinceSave() const noexcept {
    return additions_since_save_;
}

const std::string& MusicManager::HistoryFile() const noexcept {
    return history_file_;
}

void MusicManager::RecordInHistory(const Track& track) {
    history_.push_front(track);
    while (history_.size() > history_limit_) {
        history_.pop_back();
    }

    ++additions_since_save_;
    if (save_every_ != 0 && additions_since_save_ >= save_every_) {
        WriteHistory();
        additions_since_save_ = 0;
    }
}

void MusicManager::WriteHistory() const {
    std::ofstream out(history_file_, std::ios::out | std::ios::trunc);
    if (!out) {
        throw std::runtime_error("cannot open history file: " + history_file_);
    }

    for (const Track& track : history_) {
        out << track << '\n';
    }
}
