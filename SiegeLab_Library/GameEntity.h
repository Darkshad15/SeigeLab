#pragma once

class GameEntity {
public:
    
    virtual ~GameEntity() = default;          
    virtual void draw() = 0;                  
    virtual void unregisterColliders() {}     
};
