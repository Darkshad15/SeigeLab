#pragma once


class SceneObjects
{
private:
    
    int id; 

public:
    void CreateEntity(); // argument constructeur 
    
    void get(int id);
    
    void flushRemovals();
    
};

