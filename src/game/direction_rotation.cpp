static inline int wrapRotation(int count, int value) {
    if (count > value)
        return value;
    return value - count;
}

extern "C" int __fastcall Direction_ToSpriteRotation(unsigned direction, int rotations) {
    if (rotations <= 0)
        return 0;

    direction &= 0xff0000;
    unsigned scaled = static_cast<unsigned>(rotations);
    direction >>= 16;
    scaled *= direction;
    scaled += 128;
    int rounded = static_cast<int>(scaled);
    int rotation = rounded / 256;
    return wrapRotation(rotations, rotation);
}
