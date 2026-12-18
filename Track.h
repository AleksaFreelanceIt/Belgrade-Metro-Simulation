
#ifndef RAILWAY_STATION_DOMAIN_TRACK_H
#define RAILWAY_STATION_DOMAIN_TRACK_H

#include <cstdint>

using namespace std;

/*Identifikatori*/
using TrackId = uint32_t;
using StationId = uint32_t;
using TrainId = uint32_t;

/*Dozvoljeni smerovi kretanja*/
enum class TrackDirection {
    Forward,
    Backward,
    Both
};

class Track {
private:
    /*Identifikacija koloseka*/
    TrackId id;

    /*Stanice koje kolosek povezuje*/
    StationId startStation;
    StationId endStation;

    /*Fizicke karakteristike*/
    double length;
    double speedLimit;

    /*Stanje koloseka*/
    bool occupied;
    TrackDirection direction;

    /*ID voza koji trenutno zauzima kolosek*/
    TrainId occupyingTrain;

public:
    /*Konstruktor */
    Track(
        TrackId id,
        StationId startStation,
        StationId endStation,
        double length,
        double speedLimit,
        TrackDirection direction
    );

    /* Getteri */
    TrackId getId() const;

    StationId getStartStation() const;
    StationId getEndStation() const;

    double getLength() const;
    double getSpeedLimit() const;

    bool isOccupied() const;
    TrackDirection getDirection() const;

    TrainId getOccupyingTrain() const;

    /* Operacije nad kolosekom */
    bool occupy(TrainId trainId);
    bool release();

    /* Provera povezanosti sa stanicom */
    bool connects(StationId stationId) const;

    /* Provera dozvoljenog smera */
    bool allowsDirection(
        StationId from,
        StationId to
    ) const;
};

#endif
