#include "../../include/game/Room.h"

namespace game {

Room::Room(const std::string& roomId, const std::string& hostSessionId)
    : roomId_(roomId), hostSessionId_(hostSessionId), currentPlayer_(1)
{
    // 初始化15x15的棋盘
    board_.resize(15, std::vector<int>(15, 0));
}

const std::string& Room::getId() const
{
    return roomId_;
}

const std::string& Room::getHostSessionId() const
{
    return hostSessionId_;
}

const std::string& Room::getGuestSessionId() const
{
    return guestSessionId_;
}

bool Room::isFull() const
{
    return !guestSessionId_.empty();
}

bool Room::hasPlayer(const std::string& sessionId) const
{
    return sessionId == hostSessionId_ || sessionId == guestSessionId_;
}

bool Room::isHost(const std::string& sessionId) const
{
    return sessionId == hostSessionId_;
}

bool Room::addGuest(const std::string& guestSessionId)
{
    if (isFull()) {
        return false;
    }
    guestSessionId_ = guestSessionId;
    return true;
}

void Room::removePlayer(const std::string& sessionId)
{
    if (sessionId == hostSessionId_) {
        // 房主离开，房间解散
        hostSessionId_.clear();
        guestSessionId_.clear();
    } else if (sessionId == guestSessionId_) {
        // 客人离开
        guestSessionId_.clear();
    }
}

void Room::setBoard(const std::vector<std::vector<int>>& board)
{
    board_ = board;
}

const std::vector<std::vector<int>>& Room::getBoard() const
{
    return board_;
}

void Room::setCurrentPlayer(int player)
{
    currentPlayer_ = player;
}

int Room::getCurrentPlayer() const
{
    return currentPlayer_;
}

} // namespace game
