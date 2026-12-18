
#ifndef RAILWAY_STATION_DOMAIN_STATION_H
#define RAILWAY_STATION_DOMAIN_STATION_H

#include <string>
#include <vector>
#include <cstddef>
#include <cstdint>

using namespace std;

using StationId = uint32_t;
using TrackId = uint32_t;
using PassengerId = uint32_t;

struct Position {
    double x = 0.0;
    double y = 0.0;
};

class Station {
private:
    StationId id;
    string name;
    Position position;

    int platformCapacity;

    vector<PassengerId> waitingPassengers;
    vector<TrackId> connectedTracks;

public:
    Station(
        StationId id,
        const string& name,
        Position position,
        int platformCapacity
    );

    /* Getters */
    StationId getId() const;
    const string& getName() const;
    Position getPosition() const;

    int getPlatformCapacity() const;

    size_t getWaitingPassengerCount() const;

    const vector<PassengerId>&
    getWaitingPassengers() const;

    const vector<TrackId>&
    getConnectedTracks() const;

    /*Station operations*/
    bool addPassenger(PassengerId passengerId);
    bool removePassenger(PassengerId passengerId);

    bool addTrack(TrackId trackId);
    bool removeTrack(TrackId trackId);

    bool hasAvailableCapacity() const;
};

#endif
