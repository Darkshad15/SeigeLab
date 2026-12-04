#pragma once


// Le slot est recyclé, la génération change à chaque recyclage : un ancien
// identifiant ne retrouve donc jamais un nouvel objet.
struct EntityId
{
  int slot;
  int generation;
};


