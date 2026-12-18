#include "Querier.h"
#include "Datatypes.h"
#include "RepositoryManager.h"
#include "Tokeniser.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <glib.h>
#include <time.h>

#define MAX_FIELDS        15
#define DEFAULT_SEPARATOR ';'
#define QUERIER_ERROR()   strdup("\n") 

// max size of each query's arg vector
// used by interpretCommand() method

#define MAXARGS_Q1 1
#define MAXARGS_Q2 2
#define MAXARGS_Q3 2
#define MAXARGS_Q4 2
#define MAXARGS_Q5 1
#define MAXARGS_Q6 1

// indices of each arg in the arg vector
// used by interpretQ<N>() functions

#define ARG_Q1_AIRPORT_CODE   0
#define ARG_Q2_N_LIST_ENTRIES 0
#define ARG_Q2_MANUFACTURER   1
#define ARG_Q3_DATE_FROM      0
#define ARG_Q3_DATE_TO        1
#define ARG_Q4_DATE_FROM      0
#define ARG_Q4_DATE_TO        1
#define ARG_Q5_N_LIST_ENTRIES 0
#define ARG_Q6_NATIONALITY    0















typedef struct QueryStats QueryStats;
struct QueryStats {
    int    queryId;
    int    executionCount;
    long long elapsedTotal; // nanoseconds
};


QueryStats * QueryStats_new(int queryId) {
    QueryStats * self = malloc(sizeof *self);
    self->queryId = queryId;
    self->executionCount = 0;
    self->elapsedTotal = 0;
    return self;
}

void QueryStats_destroy(QueryStats * self) {
    if (self) {
        free(self);
    }
}

void QueryStats_addExecution(QueryStats * const self, long long nanoseconds) {
    self->executionCount++;
    self->elapsedTotal += nanoseconds;
}

int QueryStats_getExecutionCount(const QueryStats * const self) {
    return self->executionCount;
}

long long QueryStats_getElapsedTotal(const QueryStats * const self) {
    return self->elapsedTotal;
}

double QueryStats_getElapsedAvg(const QueryStats * const self) {
    return (self->executionCount == 0) ? 0.0 : (double)self->elapsedTotal / self->executionCount;
}

int QueryStats_compareId(const void * self, const void * other) {
    const int s = ((const QueryStats * const)self)->queryId;
    const int o = ((const QueryStats * const)other)->queryId;
    return (s > o) - (s < o);
}

void QueryStats_print(const QueryStats * const self) {
    if (!self) return;

    printf("[Query %d] "
        "\033[36m" "%d" "\033[0m" " executions, "
        "\033[36m" "~%.6f ms" "\033[0m" " each.",
        self->queryId,
        self->executionCount,
        QueryStats_getElapsedAvg(self)/1e6   //ns->ms
    );
}






























struct Querier {

    // business logic provider
    const RepositoryManager * manager;

    // queryId -> queryStats
    GHashTable * queryStatsMap;

    // overall statistics
    QueryStats * queryStatsGlobal;
};

Querier * Querier_new(const void * const repositoryManager) {
    Querier * self = malloc(sizeof *self);
    self->manager              = repositoryManager;
    self->queryStatsMap        = g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, (GDestroyNotify)QueryStats_destroy);
    self->queryStatsGlobal     = QueryStats_new(0);
    return self;
}

void Querier_destroy(Querier * self) {
    if (!self) return;
    if (self->queryStatsMap)    g_hash_table_destroy(self->queryStatsMap);
    if (self->queryStatsGlobal) QueryStats_destroy(self->queryStatsGlobal);
    free(self);
}

void Querier_addExecution(Querier * const self, int queryId, long long elapsed) {
    QueryStats * queryStats = g_hash_table_lookup(self->queryStatsMap, GINT_TO_POINTER(queryId));

    if (!queryStats) {
        queryStats = QueryStats_new(queryId);
        g_hash_table_insert(self->queryStatsMap, GINT_TO_POINTER(queryId), queryStats);
    }

    QueryStats_addExecution(queryStats, elapsed);
    QueryStats_addExecution(self->queryStatsGlobal, elapsed);
}




void Querier_printStats(const Querier * const self) {

    GPtrArray * queryStats = g_hash_table_get_values_as_ptr_array(self->queryStatsMap);
    g_ptr_array_sort_values(queryStats, QueryStats_compareId);

    for (uint i=0; i<queryStats->len; i++) {
        QueryStats_print(g_ptr_array_index(queryStats, i));
        puts("");
    }

    g_ptr_array_unref(queryStats);

    printf("[Query Total] "
        "\033[36m" "%d"       "\033[0m" " executions, "
        "\033[36m" "~%.6f ms" "\033[0m" " elapsed.\n",
        QueryStats_getExecutionCount(self->queryStatsGlobal),
        QueryStats_getElapsedTotal(self->queryStatsGlobal)/1e6   //ns->ms
    );
}



















static char * interpretQ1(Querier * self, char separator, int argc, char ** argv) { 

    // Airport Details //
    // "<code>" -> airportCode,name,city,country,type,arrivalCount,departureCount

    return RepositoryManager_query1(self->manager, separator, argv[ARG_Q1_AIRPORT_CODE]);
}

static char * interpretQ2(Querier * self, char separator, int argc, char ** argv) {

    // Most Frequent Aircrafts //
    // "<N> [manufacturer]" -> aircraftIdentifier;manufacturer;model;flightFrequency
    //                      -> ... {up to N rows} ... 
    
    uint maxN = atoi(argv[ARG_Q2_N_LIST_ENTRIES]);
    const char * manufacturerName = (argc==2) ? argv[ARG_Q2_MANUFACTURER] : NULL;

    return RepositoryManager_query2(self->manager, separator, maxN, manufacturerName);
}

static char * interpretQ3(Querier * self, char separator, int argc, char ** argv) {

    // Most Frequent Origin Within Range (i.e. airport with the most departures) //
    // "<dateFrom> <dateTo>" -> airportCode;name;city;country;departureFrequency

    Date * const minDate = Date_fromString(argv[ARG_Q3_DATE_FROM]);
    Date * const maxDate = Date_fromString(argv[ARG_Q3_DATE_TO]);

    if (!minDate || !maxDate) return QUERIER_ERROR();

    int min = Date_getDatePack(minDate);
    int max = Date_getDatePack(maxDate);

    Date_destroy(minDate);
    Date_destroy(maxDate);

    return RepositoryManager_query3(self->manager, separator, min, max);    
}

static char * interpretQ4(Querier * self, char separator, int argc, char ** argv) {
    
    // Most Frequent Major Spender (on a weekly top 10 basis) //
    // "[<dateFrom> <dateTo>]" -> documentNr;firstName;lastName;dateOfBirth;nationality;frequency

    int min=0, max=0;
    bool ranged = argc==2;

    if (ranged) {
        Date * const earliestDate = Date_fromString(argv[ARG_Q4_DATE_FROM]);
        Date * const latestDate   = Date_fromString(argv[ARG_Q4_DATE_TO]);
        
        min = Date_getWeek(earliestDate);
        max = Date_getWeek(latestDate);
        
        Date_destroy(earliestDate);
        Date_destroy(latestDate);
    }

    return RepositoryManager_query4(self->manager, separator, ranged, min, max);
}

static char * interpretQ5(Querier * self, char separator, int argc, char ** argv) {
    
    // Most Delayed Airline (on average) //
    // "<N>" -> airline;delayFrequency;meanDelay
    //       -> ... {up to N rows} ...
    
    return RepositoryManager_query5(self->manager, separator, atoi(argv[ARG_Q5_N_LIST_ENTRIES]));

}

static char * interpretQ6(Querier * self, char separator, int argc, char ** argv) {    

    // Most Frequent Destination of Nationality //
    // "<nationality>" -> code;nationalityPassengerFrequency

    return RepositoryManager_query6(self->manager, separator, argv[ARG_Q6_NATIONALITY]);
}




















static bool parseQueryId(char *arg, int *out_queryId, char *out_separator) {
    if (arg == NULL) {
        return false;
    }
    
    size_t len = strlen(arg);
    if (len == 0 || len > 2) {
        return false;
    }

    if (!isdigit(arg[0])) {
        return false;
    }
    
    *out_queryId = arg[0] - '0';
    
    if (len == 2) {
        if (arg[1] == 'S') {
            *out_separator = '=';
            return true;
        } else {
            return false;
        }
    }
    
    return true;
}













typedef char * (QueryInterpreterFn)(
    Querier * self,
    char      separator,
    int       argc,
    char **   argv
);

typedef struct {
    QueryInterpreterFn * queryInterpreterFn;
    int                  argcMax;
} QueryInterpreter;


char * Querier_interpretCommand(const Querier * const self, int argc, char * argv[]) {

    // argv[0]: 
    //  - Query identifier. 
    //  - Has format "<queryNr>[S]". 
    //  - If 'S' present, then use '=' as output token separator.
    // 
    // argv[1]:
    //  - String of arguments passed to the query-specific interpreter.

    int  queryId   = 0;
    char separator = DEFAULT_SEPARATOR;

    // empty return if no queryId
    if (argc < 1
    ||  !parseQueryId(argv[0], &queryId, &separator)) {
        return QUERIER_ERROR();
    }

    static const QueryInterpreter interpreters[] = {
        { 0 }, // unused index
        { interpretQ1, MAXARGS_Q1 },
        { interpretQ2, MAXARGS_Q2 },
        { interpretQ3, MAXARGS_Q3 },
        { interpretQ4, MAXARGS_Q4 },
        { interpretQ5, MAXARGS_Q5 },
        { interpretQ6, MAXARGS_Q6 },
    };

    // empty return if invalid queryId or no query function present 
    if (queryId <= 0
    ||  queryId >= (int)G_N_ELEMENTS(interpreters) 
    ||  interpreters[queryId].queryInterpreterFn == NULL) {
        return QUERIER_ERROR();
    }

    char * query_argv[interpreters[queryId].argcMax];
    memset(query_argv, 0, sizeof(query_argv));

    int query_argc = Tokeniser_tokeniseCommandLine(
        argv[1], query_argv, interpreters[queryId].argcMax, ' '
    );

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    char * const result = interpreters[queryId].queryInterpreterFn(self, separator, query_argc, query_argv);
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    long long nanoseconds = (end.tv_sec-start.tv_sec)*1e9 + (end.tv_nsec-start.tv_nsec);
    Querier_addExecution(self, queryId, nanoseconds);

    return result;
}
