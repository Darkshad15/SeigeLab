#pragma once

//template <class T>;


struct ObjectPool
{

public :
    void Create();
    
    void GetId(int id);
    
    void Destroy(int id);
    
    void Clear();
    
    
};
