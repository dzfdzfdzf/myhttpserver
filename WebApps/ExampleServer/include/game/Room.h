#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <vector>
#include <memory>

namespace game {

class Room {
public:
    Room(const std::string& roomId, const std::string& hostSessionId);
    
    const std::string& getId() const;
    const std::string& getHostSessionId() const;
    const std::string& getGuestSessionId() const;
    bool isFull() const;
    bool hasPlayer(const std::string& sessionId) const;
    bool isHost(const std::string& sessionId) const;
    
    bool addGuest(const std::string& guestSessionId);
    void removePlayer(const std::string& sessionId);
    
    // 游戏相关方法
    void setBoard(const std::vector<std::vector<int>>& board);
    const std::vector<std::vector<int>>& getBoard() const;
    void setCurrentPlayer(int player);
    int getCurrentPlayer() const;
    
private:
    std::string roomId_;
    std::string hostSessionId_;
    std::string guestSessionId_;
    std::vector<std::vector<int>> board_;
    int currentPlayer_; // 1 for host, 2 for guest
};

} // namespace game

#endif // ROOM_H
