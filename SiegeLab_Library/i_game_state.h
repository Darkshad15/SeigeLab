#pragma once


// Déclaration anticipée : GameController inclut les états, l'inverse
// créerait une inclusion circulaire.
class GameController;

class IGameState
{
 public:
  virtual ~IGameState() = default;
  virtual void OnEnter(GameController& _context) = 0;
  virtual void OnExit(GameController& _context) = 0;
};

