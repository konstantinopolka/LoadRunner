#include "Stats.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

Stats::Stats(const std::string& filePath) : m_filePath(filePath) {
    load();
}

void Stats::recordSession(const SessionStats& s) {
    ++m_all.totalGames;
    if (s.won) ++m_all.totalWins;
    else       ++m_all.totalLosses;

    if (s.goldCollected > m_all.bestScore)
        m_all.bestScore = s.goldCollected;

    if (s.won) {
        if (m_all.bestWinTime == 0.0 || s.timeSec < m_all.bestWinTime)
            m_all.bestWinTime = s.timeSec;
    }

    m_all.totalGoldEver      += s.goldCollected;
    m_all.totalStepsEver     += s.stepsTotal;
    m_all.totalTeleportsEver += s.teleportsUsed;

    save();
}

std::string Stats::summaryText() const {
    auto fmtTime = [](double t) -> std::string {
        if (t <= 0.0) return "N/A";
        int m = static_cast<int>(t) / 60;
        int s = static_cast<int>(t) % 60;
        std::ostringstream ss;
        ss << std::setw(2) << std::setfill('0') << m << ":"
           << std::setw(2) << std::setfill('0') << s;
        return ss.str();
    };

    std::ostringstream out;
    out << "=== All-Time Statistics ===\n"
        << "Games played  : " << m_all.totalGames          << "\n"
        << "Wins          : " << m_all.totalWins            << "\n"
        << "Losses        : " << m_all.totalLosses          << "\n"
        << "Best score    : " << m_all.bestScore            << "\n"
        << "Best win time : " << fmtTime(m_all.bestWinTime) << "\n"
        << "Total gold    : " << m_all.totalGoldEver        << "\n"
        << "Total steps   : " << m_all.totalStepsEver       << "\n"
        << "Total teleports: " << m_all.totalTeleportsEver   << "\n";
    return out.str();
}

// ---------------------------------------------------------------------------
// File I/O – simple key=value text format
// ---------------------------------------------------------------------------

void Stats::load() {
    std::ifstream f(m_filePath);
    if (!f.is_open()) return; // first run – defaults stay zero

    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        try {
            if      (key == "total_games")      m_all.totalGames          = std::stoi(val);
            else if (key == "total_wins")        m_all.totalWins            = std::stoi(val);
            else if (key == "total_losses")      m_all.totalLosses          = std::stoi(val);
            else if (key == "best_score")        m_all.bestScore            = std::stoi(val);
            else if (key == "best_win_time")     m_all.bestWinTime          = std::stod(val);
            else if (key == "total_gold_ever")   m_all.totalGoldEver        = std::stoi(val);
            else if (key == "total_steps_ever")  m_all.totalStepsEver       = std::stoi(val);
            else if (key == "total_teleports")   m_all.totalTeleportsEver   = std::stoi(val);
        } catch (...) {
            // Ignore malformed lines
        }
    }
}

void Stats::save() const {
    std::ofstream f(m_filePath);
    if (!f.is_open()) return; // silently ignore if directory is not writable

    f << "# LoadRunner Statistics – auto-generated, do not edit manually\n"
      << "total_games="     << m_all.totalGames          << "\n"
      << "total_wins="      << m_all.totalWins            << "\n"
      << "total_losses="    << m_all.totalLosses          << "\n"
      << "best_score="      << m_all.bestScore            << "\n"
      << "best_win_time="   << std::fixed << std::setprecision(3)
                            << m_all.bestWinTime          << "\n"
      << "total_gold_ever=" << m_all.totalGoldEver        << "\n"
      << "total_steps_ever="<< m_all.totalStepsEver       << "\n"
      << "total_teleports=" << m_all.totalTeleportsEver   << "\n";
}
