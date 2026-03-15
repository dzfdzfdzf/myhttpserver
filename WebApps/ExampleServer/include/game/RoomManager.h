#ifndef ROOM_MANAGER_H
#define ROOM_MANAGER_H

#include <string>
#include <unordered_map>
#include <memory>
#include "Room.h"

namespace game {

class RoomManager {
public:
    static RoomManager& getInstance();
    
    std::string createRoom(const std::string& hostSessionId);
    bool joinRoom(const std::string& roomId, const std::string& guestSessionId);
    bool leaveRoom(const std::string& roomId, const std::string& sessionId);
    std::shared_ptr<Room> getRoom(const std::string& roomId);
    std::vector<std::string> getAvailableRooms();
    
private:
    RoomManager();
    ~RoomManager() = default;
    
    std::unordered_map<std::string, std::shared_ptr<Room>> rooms_;
    
    // 生成唯一的房间ID
    std::string generateRoomId();
};

} // namespace game

#endif // ROOM_MANAGER_H
