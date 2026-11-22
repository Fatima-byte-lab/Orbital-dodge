// Owner: Areeba
#pragma once

// The latest time the operator must act: event time minus the lead time.
double computeDeadline(double eventTime, double leadSeconds);
