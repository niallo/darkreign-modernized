struct UnitTeamIterator {
    unsigned storage[16];
};

extern "C" void __fastcall UnitTeamIterator_Prime(UnitTeamIterator *iterator);

extern "C" void __fastcall UnitTeamIterator_Start(
    UnitTeamIterator *iterator, int team, int relationshipMask, int movementType) {
    enum {
        kindWord,
        teamWord,
        relationshipMaskWord,
        movementTypeWord,
        currentTeamWord,
        currentMovementTypeWord
    };

    iterator->storage[kindWord] = 0;
    iterator->storage[teamWord] = team;
    iterator->storage[relationshipMaskWord] = relationshipMask;
    iterator->storage[movementTypeWord] = movementType;
    iterator->storage[currentTeamWord] = team;
    if (relationshipMask)
        iterator->storage[currentTeamWord] = 0;

    if (movementType == 6) {
        iterator->storage[currentMovementTypeWord] = 0;
        UnitTeamIterator_Prime(iterator);
        return;
    }
    iterator->storage[currentMovementTypeWord] = movementType;
    UnitTeamIterator_Prime(iterator);
}
