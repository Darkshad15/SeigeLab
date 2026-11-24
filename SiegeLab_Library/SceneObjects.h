#pragma once

class SceneObjects
{
private:
    
    int id; 

public:
    void CreateEntity(); // argument constructeur 
    
    void getID(int id);
    
    void flushRemovals();
    
};

