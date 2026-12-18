#include "BatchExecution.h"
#include "Parser.h"
#include "Querier.h"
#include "time.h"
#include "RepositoryManager.h"
#include "FileUtilities.h"
#include "Validation.h"
#include "TestUtilities.h"
#include <stdio.h>

#define RESULTS_DIR "resultados"






void BatchExecution(const char * datasetDir, const char * commandsFilename, const char * const expectedResultsDir) {

    bool testMode = expectedResultsDir != NULL;
    RepositoryManager * manager = RepositoryManager_new();
    
    Validation_init(manager);
    
    // measure data loading time.
    time_t loadStart, loadEnd;
    loadStart = clock();
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // AIRPORTS
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // fetch source & error files.
    FILE * airport_srcStream = FileUtilities_Read_openFile(datasetDir, "airports.csv");
    FILE * airport_errStream = FileUtilities_Write_createFile("dataset-errors", "airports_errors.csv");
    if (testMode) printf("[airports.csv] " "\033[36m" "%u" "\033[0m" " lines found.\n",FileUtilities_countLines(airport_srcStream));    
    
    // insert valid source records into repository.
    Parser_loadData(Validation_validAirport, airport_srcStream, airport_errStream);
    if (airport_srcStream) fclose(airport_srcStream);        
    if (airport_errStream) fclose(airport_errStream);        


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // AIRCRAFTS
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    FILE * aircraft_srcStream = FileUtilities_Read_openFile(datasetDir, "aircrafts.csv");
    FILE * aircraft_errStream = FileUtilities_Write_createFile("dataset-errors", "aircrafts_errors.csv");
    if (testMode) printf("[aircrafts.csv] " "\033[36m" "%u" "\033[0m" " lines found.\n", FileUtilities_countLines(aircraft_srcStream));
    
    Parser_loadData(Validation_validAircraft, aircraft_srcStream, aircraft_errStream);
    if (aircraft_srcStream) fclose(aircraft_srcStream);
    if (aircraft_errStream) fclose(aircraft_errStream);
    
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // PASSENGERS
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    FILE * passenger_srcStream = FileUtilities_Read_openFile(datasetDir, "passengers.csv");
    FILE * passenger_errStream = FileUtilities_Write_createFile("dataset-errors", "passengers_errors.csv");    
    if (testMode) printf("[passengers.csv] " "\033[36m" "%u" "\033[0m" " lines found.\n", FileUtilities_countLines(passenger_srcStream));   
    
    Parser_loadData(Validation_validPassenger, passenger_srcStream, passenger_errStream);
    if (passenger_srcStream) fclose(passenger_srcStream);
    if (passenger_errStream) fclose(passenger_errStream);
    
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // FLIGHTS 
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    FILE * flight_srcStream = FileUtilities_Read_openFile(datasetDir, "flights.csv");
    FILE * flight_errStream = FileUtilities_Write_createFile("dataset-errors", "flights_errors.csv");
    if (testMode) printf("[flights.csv] " "\033[36m" "%u" "\033[0m" " lines found.\n", FileUtilities_countLines(flight_srcStream));
    
    Parser_loadData(Validation_validFlight, flight_srcStream, flight_errStream);
    if (flight_srcStream) fclose(flight_srcStream);
    if (flight_errStream) fclose(flight_errStream);

    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // RESERVATIONS
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    FILE * reservation_srcStream  = FileUtilities_Read_openFile(datasetDir, "reservations.csv");
    FILE * reservation_errStream  = FileUtilities_Write_createFile("dataset-errors", "reservations_errors.csv");
    if (testMode) printf("[reservations.csv] " "\033[36m" "%u" "\033[0m" " lines found.\n", FileUtilities_countLines(reservation_srcStream));
    
    Parser_loadData(Validation_validReservation, reservation_srcStream, reservation_errStream);
    if (reservation_srcStream) fclose(reservation_srcStream);
    if (reservation_errStream) fclose(reservation_errStream);
    
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    loadEnd = clock();

    Validation_end();
    RepositoryManager_preprocess(manager);

    Querier * querier = Querier_new(manager);
    FILE    * commands_srcStream = FileUtilities_Read_openFile(".", commandsFilename);
    int inputLines = Parser_loadCommands((Parser_InterpreterFn)Querier_interpretCommand, querier, commands_srcStream, RESULTS_DIR);


    if (testMode) {
        long   peakMem   = TestUtilities_getPeakMemKilobytes();
        double diffRatio = TestUtilities_getResultDiffRatio(RESULTS_DIR, expectedResultsDir, commandsFilename);
        Querier_printStats(querier);
        printf("[Memory] "  "\033[36m" "%ld KB" "\033[0m" " peak usage.\n",
            peakMem
        );
        printf("[Output] "   "\033[36m" "%d"     "\033[0m" " outputs, "
                             "\033[36m" "%.3f%%" "\033[0m" " different from exepected.\n",
           inputLines-1,
           diffRatio*100
        );
        printf("[Datasets] " "\033[36m" "%.3f s" "\033[0m" " loading time.\n",
            (double)(loadEnd-loadStart)/CLOCKS_PER_SEC
        );
    }


    Querier_destroy(querier);
    RepositoryManager_destroy(manager);        
}
