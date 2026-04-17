#pragma once
#include <string>

// ---------------------------------------------------------------------------
// Stats – Phase 5: in-session tracking + file persistence
//
// All-time aggregate statistics are loaded from / saved to a plain-text file
// (stats.txt) in the same directory as the executable.  The format is simple
// key=value pairs, one per line, so it can be inspected or edited with any
// text editor.
// ---------------------------------------------------------------------------

struct SessionStats {
    int    goldCollected   = 0;
    int    goldTarget      = 0;  // total gold bars in the level
    int    stepsTotal      = 0;
    int    teleportsUsed   = 0;
    double timeSec         = 0.0;
    bool   won             = false;
};

struct AllTimeStats {
    int    totalGames      = 0;
    int    totalWins       = 0;
    int    totalLosses     = 0;
    int    bestScore       = 0;  // most gold in a single game
    double bestWinTime     = 0.0; // fastest win (seconds); 0 means no win yet
    int    totalGoldEver   = 0;
    int    totalStepsEver  = 0;
    int    totalTeleportsEver = 0;
};

class Stats {
public:
    explicit Stats(const std::string& filePath = "stats.txt");

    // Incorporate a finished session into the all-time stats and save
    void recordSession(const SessionStats& s);

    // Accessors
    const AllTimeStats& allTime() const { return m_all; }

    // Human-readable multi-line summary of all-time stats
    std::string summaryText() const;

private:
    std::string    m_filePath;
    AllTimeStats   m_all;

    void load();
    void save() const;
};
