// MIT License - see LICENSE
//
// The thermostat that the server shares: the room's temperature moves towards
// the target while the mode heats or cools, a boost raises the target for a
// while, and an alarm goes off when the room gets too warm.
#pragma once

// A program that has both the source and the replica includes
// rep_thermostat_merged.h first.
#ifndef THERMOSTAT_MERGED
#include "rep_thermostat_source.h"
#endif

#include <QTimer>

#include <numeric>
#include <vector>

class Thermostat : public ThermostatSimpleSource {
public:
  explicit Thermostat(QObject *parent = nullptr)
      : ThermostatSimpleSource(parent) {
    m_timer.setInterval(100);
    QObject::connect(&m_timer, &QTimer::timeout, this, [this] { step(); });
    m_timer.start();
  }

  void boost(int minutes) override {
    // One minute of the boost is one step of the simulation here, so that the
    // example runs quickly.
    m_boostSteps = minutes;
    setTarget(target() + 2.0);
  }

  double average() override {
    if (m_history.empty())
      return temperature();
    return std::accumulate(m_history.begin(), m_history.end(), 0.0) /
           static_cast<double>(m_history.size());
  }

private:
  void step() {
    double t = temperature();
    if (mode() == Heat && t < target())
      t = std::min(target(), t + 0.5);
    else if (mode() == Cool && t > target())
      t = std::max(target(), t - 0.5);
    setTemperature(t);
    m_history.push_back(t);
    if (m_history.size() > 50)
      m_history.erase(m_history.begin());
    if (m_boostSteps > 0 && --m_boostSteps == 0)
      setTarget(target() - 2.0);
    if (t > 28.0)
      emit alarm(QStringLiteral("The room is at %1 degrees").arg(t));
  }

  QTimer m_timer;
  std::vector<double> m_history;
  int m_boostSteps = 0;
};
