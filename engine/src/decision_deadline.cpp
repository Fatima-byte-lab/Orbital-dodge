// Owner: Areeba
#include "decision_deadline.h"

double computeDeadline(double eventTime, double leadSeconds) {
    return eventTime - leadSeconds;
}
