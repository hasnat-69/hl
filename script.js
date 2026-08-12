const laneNames = [
  "Lane A (North)",
  "Lane B (South)",
  "Lane C (East)",
  "Lane D (West)"
];

const lanesContainer = document.getElementById("lanes");

laneNames.forEach((name, index) => {
  lanesContainer.insertAdjacentHTML("beforeend", `
    <div class="lane">
      <h3>${name}</h3>
      <label for="vehicles-${index}">Number of vehicles</label>
      <input id="vehicles-${index}" type="number" min="0" value="0">

      <label class="checkbox">
        <input id="emergency-${index}" type="checkbox">
        Emergency / Ambulance
      </label>
    </div>
  `);
});

function calculatePriority(lane) {
  return lane.emergency ? 1000 + lane.vehicleCount : lane.vehicleCount;
}

document.getElementById("optimizeBtn").addEventListener("click", () => {
  const lanes = laneNames.map((name, index) => {
    const vehicleInput = document.getElementById(`vehicles-${index}`);
    const emergencyInput = document.getElementById(`emergency-${index}`);

    const vehicleCount = Math.max(0, Number(vehicleInput.value) || 0);
    const emergency = emergencyInput.checked;

    return {
      name,
      vehicleCount,
      emergency,
      priorityScore: calculatePriority({ vehicleCount, emergency })
    };
  });

  const statusGrid = document.getElementById("statusGrid");
  statusGrid.innerHTML = lanes.map(lane => `
    <div class="result ${lane.emergency ? "emergency" : "normal"}">
      <h3>${lane.name}</h3>
      <div>Vehicles: <strong>${lane.vehicleCount}</strong></div>
      <div>Emergency: <strong>${lane.emergency ? "YES 🚑" : "NO"}</strong></div>
      <div class="score">${lane.priorityScore}</div>
      <div class="muted">Priority Score</div>
    </div>
  `).join("");

  const sorted = [...lanes].sort((a, b) => b.priorityScore - a.priorityScore);

  document.getElementById("sequence").innerHTML = sorted.map((lane, index) => {
    let reason;

    if (lane.emergency) {
      reason = "Emergency vehicle cleared first!";
    } else if (lane.vehicleCount > 0) {
      reason = "Cleared based on vehicle density.";
    } else {
      reason = "No traffic in this lane.";
    }

    return `
      <div class="step">
        <div class="step-number">${index + 1}</div>
        <div>
          <strong>GREEN LIGHT → ${lane.name}</strong>
          <span class="muted">
            Priority: ${lane.priorityScore} • Vehicles: ${lane.vehicleCount} • ${reason}
          </span>
        </div>
      </div>
    `;
  }).join("");

  document.getElementById("statusSection").classList.remove("hidden");
  document.getElementById("sequenceSection").classList.remove("hidden");

  document.getElementById("statusSection").scrollIntoView({
    behavior: "smooth",
    block: "start"
  });
});
