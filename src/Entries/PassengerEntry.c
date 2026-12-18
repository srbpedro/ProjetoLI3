#include "PassengerEntry.h"
#include "Datatypes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct PassengerEntry {
    
    // name: <firstName>\0<lastName>\0 (both self-owned)
    const char * name;    
    const char * lastName;
    
    const void * nationality;    
    
    int          dateOfBirth;
    int          documentNumber;
};

PassengerEntry * PassengerEntry_new(int documentNumber, const char * const firstName, const char * const lastName, const void * nationality, const void * const dateOfBirth) {
    PassengerEntry * self = malloc(sizeof(PassengerEntry));
    self->documentNumber  = documentNumber;
    self->nationality     = nationality;

    int Y,M,D;
    Date_getYMD(dateOfBirth, &Y, &M, &D);
    self->dateOfBirth = DATE_INTPACK(Y, M, D); 

    // total size needed: firstName + \0 + lastName + \0
    const size_t firstNameLen = strlen(firstName);
    const size_t lastNameLen  = strlen(lastName);

    // allocate single buffer
    self->name = malloc(firstNameLen + 1 + lastNameLen + 1);
    
    // copy first name
    char * pos = self->name;
    memcpy(pos, firstName, firstNameLen);
    pos[firstNameLen] = '\0';
    
    // copy last name after first name's null terminator
    pos += firstNameLen + 1;
    self->lastName = pos;
    memcpy(pos, lastName, lastNameLen);
    pos[lastNameLen] = '\0';

    return self;
}

void PassengerEntry_destroy(PassengerEntry * self) {
    if (!self) return;
    free(self->name);
    free(self);
}

int PassengerEntry_getDocumentNumber(const PassengerEntry * const self) {
    return self->documentNumber;
}

int PassengerEntry_compareDocumentNumber(const void * self, const void * other) {
    const int s = ((const PassengerEntry * const )self)->documentNumber;
    const int o = ((const PassengerEntry * const )other)->documentNumber;
    return (s > o) - (s < o); 
}

void PassengerEntry_getDateOfBirth(const PassengerEntry * const self, int * out_year, int * out_month, int * out_day) {
    DATE_INTUNPACK(self->dateOfBirth, *out_year, *out_month, *out_day);
}           

const void * PassengerEntry_getNationality(const PassengerEntry * const self) {
    return self->nationality;
}

const char * PassengerEntry_getFirstName(const PassengerEntry * const self) {
    return self->name;
}

const char * PassengerEntry_getLastName(const PassengerEntry * const self) {
    return self->lastName;
}

void PassengerEntry_print(const PassengerEntry * const self) {
    if (!self) return;

    int Y,M,D;
    DATE_INTUNPACK(self->dateOfBirth, Y,M,D);
    char dateOfBirth[32];
    sprintf(dateOfBirth, "%04d-%02d-%02d", Y,M,D);

    printf("Passenger{"
        "docNr=\033[32m%d\033[0m, "
        "name=\033[32m\"%s %s\"\033[0m, "
        "nationality=\033[32m%p\033[0m, "
        "dateOfBirth=\033[32m\"%s\"\033[0m"
        "}",
        self->documentNumber, 
        self->name, 
        self->lastName, 
        self->nationality,
        dateOfBirth);   
}
