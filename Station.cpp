
#include "Station.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

Station::Station(
    StationId id,
    const string& name,
    Position position,
    int platformCapacity
)
    : id(id),
      name(name),
      position(position),
      platformCapacity(platformCapacity)
{
    if (name.empty()) {
        throw invalid_argument(
            "Station name cannot be empty"
        );
    }

    if (platformCapacity <= 0) {
        throw invalid_argument(
            "Platform capacity must be positive"
        );
    }
}

StationId Station::getId() const {
    return id;
}

const string& Station::getName() const {
    return name;
}

Position Station::getPosition() const {
    return position;
}

int Station::getPlatformCapacity() const {
    return platformCapacity;
}

size_t Station::getWaitingPassengerCount() const {
    return waitingPassengers.size();
}

const vector<PassengerId>&
Station::getWaitingPassengers() const {
    return waitingPassengers;
}

const vector<TrackId>&
Station::getConnectedTracks() const {
    return connectedTracks;
}

bool Station::addPassenger(PassengerId passengerId) {
    if (!hasAvailableCapacity()) {
        return false;
    }

    auto it = find(
        waitingPassengers.begin(),
        waitingPassengers.end(),
        passengerId
    );

    if (it != waitingPassengers.end()) {
        return false;
    }

    waitingPassengers.push_back(passengerId);
    return true;
}

bool Station::removePassenger(PassengerId passengerId) {
    auto it = find(
        waitingPassengers.begin(),
        waitingPassengers.end(),
        passengerId
    );

    if (it == waitingPassengers.end()) {
        return false;
    }

    waitingPassengers.erase(it);
    return true;
}

bool Station::addTrack(TrackId trackId) {
    auto it = find(
        connectedTracks.begin(),
        connectedTracks.end(),
        trackId
    );

    if (it != connectedTracks.end()) {
        return false;
    }

    connectedTracks.push_back(trackId);
    return true;
}

bool Station::removeTrack(TrackId trackId) {
    auto it = find(
        connectedTracks.begin(),
        connectedTracks.end(),
        trackId
    );

    if (it == connectedTracks.end()) {
        return false;
    }

    connectedTracks.erase(it);
    return true;
}

bool Station::hasAvailableCapacity() const {
    return waitingPassengers.size()
        < static_cast<size_t>(platformCapacity);
}
