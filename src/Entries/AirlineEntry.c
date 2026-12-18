#include "AirlineEntry.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>


struct AirlineEntry {
    char * name;
    int    delaySum;
    int    delayCount;
    float  delayAvg;
};

AirlineEntry * AirlineEntry_new(const char * name) { 
    AirlineEntry * self = malloc(sizeof *self);
    self->name          = strdup(name);
    self->delayCount    = 0;
    self->delaySum      = 0;
    self->delayAvg      = 0;
    return self;
}

void AirlineEntry_destroy(AirlineEntry * self) {
    if (self) {
        free(self->name);
        free(self);
    }
}

void AirlineEntry_addDelay(AirlineEntry * const self, int delay) {
    self->delayCount++;
    self->delaySum += delay;
}

void AirlineEntry_updateAvgDelay(AirlineEntry * const self) {
    const float avg = self->delaySum / (float)self->delayCount;  
    self->delayAvg = floor(avg * 1000 + 0.5) / 1000; // round to 3 decimal places
;
}

const char * AirlineEntry_getName(const AirlineEntry * const self) {
    return self->name;
}

int AirlineEntry_getDelayCount(const AirlineEntry * const self) {
    return self->delayCount;
}

float AirlineEntry_getAvgDelay(const AirlineEntry * const self) {
    return self->delayAvg;
}

void AirlineEntry_sorted(const AirlineEntry ** arr, unsigned int n) {
    
    if (!arr || n<2) return;

    for (uint i = 1; i < n; i++) {
        const AirlineEntry * k_airline = arr[i];
        float k_avg = k_airline->delayAvg;
        const char * k_name = k_airline->name;
        
        int j = i-1;
        
        while (j >= 0) {
            float avg = arr[j]->delayAvg;
            
            if (avg < k_avg
            || (avg == k_avg && strcmp(arr[j]->name, k_name) > 0)) {
            
                arr[j+1] = arr[j];
                j--;
            
            } else {
                break;
            }
        }
        
        arr[j + 1] = k_airline;
    }
}
