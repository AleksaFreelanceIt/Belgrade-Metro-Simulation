
#include "Track.h"

#include <stdexcept>

using namespace std;

 /*Konstruktor*/
Track::Track(
    TrackId id,
    StationId startStation,
    StationId endStation,
    double length,
    double speedLimit,
    TrackDirection direction
)
    : id(id),
      startStation(startStation),
      endStation(endStation),
      length(length),
      speedLimit(speedLimit),
      occupied(false),
      direction(direction),
      occupyingTrain(0)
{
    if (startStation == endStation) {
        throw invalid_argument(
            "Track cannot connect a station to itself"
        );
    }

    if (length <= 0) {
        throw invalid_argument(
            "Track length must be positive"
        );
    }

    if (speedLimit <= 0) {
        throw invalid_argument(
            "Speed limit must be positive"
        );
    }
}

/* Getteri */

TrackId Track::getId() const {
    return id;
}

StationId Track::getStartStation() const {
    return startStation;
}

StationId Track::getEndStation() const {
    return endStation;
}

double Track::getLength() const {
    return length;
}

double Track::getSpeedLimit() const {
    return speedLimit;
}

bool Track::isOccupied() const {
    return occupied;
}

TrackDirection Track::getDirection() const {
    return direction;
}

TrainId Track::getOccupyingTrain() const {
    return occupyingTrain;
}

/*Zauzimanje koloseka*/

bool Track::occupy(TrainId trainId) {

    // Kolosek je vec zauzet
    if (occupied) {
        return false;
    }

    // Nevalidan ID voza
    if (trainId == 0) {
        return false;
    }

    occupied = true;
    occupyingTrain = trainId;

    return true;
}

/*Oslobadjanje koloseka*/

bool Track::release() {

    // Kolosek je vec slobodan
    if (!occupied) {
        return false;
    }

    occupied = false;
    occupyingTrain = 0;

    return true;
}

/*Provera da li je stanica povezana sa kolosekom*/

bool Track::connects(StationId stationId) const {

    return stationId == startStation ||
           stationId == endStation;
}

/* Provera dozvoljenog smera kretanja */

bool Track::allowsDirection(
    StationId from,
    StationId to
) const {

    /*Provera da li su stanice povezane*/
    if (!connects(from) || !connects(to)) {
        return false;
    }

    /* Ne moze se ici iz iste stanice u istu stanicu */
    if (from == to) {
        return false;
    }

    switch (direction) {

        case TrackDirection::Forward:
            return from == startStation &&
                   to == endStation;

        case TrackDirection::Backward:
            return from == endStation &&
                   to == startStation;

        case TrackDirection::Both:
            return true;
    }

    return false;
}
