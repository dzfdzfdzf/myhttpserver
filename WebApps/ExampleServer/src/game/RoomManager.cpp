#include "../../include/game/RoomManager.h"
#include <random>
#include <algorithm>

namespace game {

RoomManager::RoomManager()
{
}

RoomManager& RoomManager::getInstance()
{
    static RoomManager instance;
    return instance;
}

std::string RoomManager::createRoom(const std::string& hostSessionId)
{
    std::string roomId = generateRoomId();
    auto room = std::make_shared<Room>(roomId, hostSessionId);
    rooms_[roomId] = room;
    return roomId;
}

bool RoomManager::joinRoom(const std::string& roomId, const std::string& guestSessionId)
{
    auto it = rooms_.find(roomId);
    if (it == rooms_.end()) {
        return false;
    }
    
    auto room = it->second;
    if (room->isFull() || room->hasPlayer(guestSessionId)) {
        return false;
    }
    
    return room->addGuest(guestSessionId);
}

bool RoomManager::leaveRoom(const std::string& roomId, const std::string& sessionId)
{
    auto it = rooms_.find(roomId);
    if (it == rooms_.end()) {
        return false;
    }
    
    auto room = it->second;
    room->removePlayer(sessionId);
    
    // 如果房间为空，移除房间
    if (room->getHostSessionId().empty()) {
        rooms_.erase(it);
    }
    
    return true;
}

std::shared_ptr<Room> RoomManager::getRoom(const std::string& roomId)
{
    auto it = rooms_.find(roomId);
    if (it == rooms_.end()) {
        return nullptr;
    }
    return it->second;
}

std::vector<std::string> RoomManager::getAvailableRooms()
{
    std::vector<std::string> availableRooms;
    for (const auto& pair : rooms_) {
        if (!pair.second->isFull()) {
            availableRooms.push_back(pair.first);
        }
    }
    return availableRooms;
}

std::string RoomManager::generateRoomId()
{
    const std::string chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, chars.size() - 1);
    
    std::string roomId;
    for (int i = 0; i < 6; i++) {
        roomId += chars[dis(gen)];
    }
    
    // 确保房间ID唯一
    while (rooms_.find(roomId) != rooms_.end()) {
        roomId.clear();
        for (int i = 0; i < 6; i++) {
            roomId += chars[dis(gen)];
        }
    }
    
    return roomId;
}

} // namespace game
