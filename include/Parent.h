#ifndef PARENT_H
#define PARENT_H

#include "DataStore.h"

class Parent {
public:
    explicit Parent(const DataStore& store);

    void checkChildProgress() const;

private:
    const DataStore& dataStore;
};

#endif
