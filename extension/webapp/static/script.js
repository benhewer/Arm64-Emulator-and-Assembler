let messageCount = 0;
const evtSource = new EventSource("stream");

function formatTime(date) {
  return date.toLocaleTimeString('en-US', {
    hour12: false,
    hour: '2-digit',
    minute: '2-digit',
    second: '2-digit'
  });
}

function updateConnectionStatus(status, isConnected) {
  const statusEl = document.getElementById("connectionStatus");
  const indicatorEl = document.getElementById("statusIndicator");
  
  statusEl.textContent = status;
  
  if (isConnected) {
    indicatorEl.classList.add("connected");
  } else {
    indicatorEl.classList.remove("connected");
  }
}

function addToLog(message, timestamp) {
  const logContainer = document.getElementById("messageLog");
  
  // Remove empty state if it exists
  const emptyState = logContainer.querySelector('.empty-state');
  if (emptyState) {
    emptyState.remove();
  }
  
  const entry = document.createElement("div");
  entry.className = "log-entry";
  entry.innerHTML = `<span class="log-timestamp">[${formatTime(timestamp)}]</span>${message}`;
  
  logContainer.insertBefore(entry, logContainer.firstChild);
  
  // Keep only the most recent 25 entries
  if (logContainer.children.length > 25) {
    logContainer.removeChild(logContainer.lastChild);
  }
}

function updateGasIndicator(status) {
  console.log(status);
  const indicator = document.getElementById("gasIndicator");
  const statusText = document.getElementById("gasStatus");

  if (status == true) {
    indicator.classList.remove("inactive");
    indicator.classList.add("active");
    statusText.textContent = "Gas Detected";
    statusText.style.color = "#ef4444";
  } 
  else if (status == false) {
    indicator.classList.remove("active");
    indicator.classList.add("inactive");
    statusText.textContent = "Safe";
    statusText.style.color = "#10b981";
  } 
  else {
    indicator.classList.remove("active", "inactive");
    statusText.textContent = "Unknown";
    statusText.style.color = "#6b7280";
  }
}

evtSource.onopen = () => {
  updateConnectionStatus("Connected", true);
  console.log("EventSource connection opened");
};

evtSource.onmessage = (event) => {
  const timestamp = new Date();
  messageCount++;

  // Parse sensor data
  const eventData = event.data.split(',');

  const data = {
    gValue: parseFloat(eventData[0]),
    latitude: parseFloat(eventData[1]),
    longitude : parseFloat(eventData[2]),
    gasStatus : parseInt(eventData[3])
  };

  // Update UI elements
  const sensorDataEl = document.getElementById("sensorData");
  sensorDataEl.textContent = event.data;
  sensorDataEl.classList.remove("loading");
  
  // Update individual sensor values
  document.getElementById("gValue").textContent = 
    data.gValue !== null ? data.gValue.toFixed(2) : "--";
  
  document.getElementById("latitude").textContent = 
    data.latitude !== null ? data.latitude.toFixed(6) : "--";
  
  document.getElementById("longitude").textContent = 
    data.longitude !== null ? data.longitude.toFixed(6) : "--";
  
  // assuming dangerous value of acceleration at 2g
  if(data.gValue > 2)
  {
    alert("ALERT: Fall detected");
  }

  // Update gas sensor indicator
  updateGasIndicator(data.gasStatus);
  
  document.getElementById("messageCount").textContent = messageCount;
  document.getElementById("lastUpdate").textContent = formatTime(timestamp);
  
  // Add to log
  addToLog(event.data, timestamp);

  // Update map if coordinates are available
  if (data.latitude !== null && data.longitude !== null) {
    const lat = data.latitude;
    const lng = data.longitude;
    const delta = 0.005;
    const mapURL = `https://www.openstreetmap.org/export/embed.html?bbox=${lng - delta},${lat - delta},${lng + delta},${lat + delta}&layer=mapnik&marker=${lat},${lng}`;
    document.getElementById("osmMap").src = mapURL;
  }
};

evtSource.onerror = (error) => {
  updateConnectionStatus("Connection Error", false);
  console.error("EventSource error:", error);
  
  const sensorDataEl = document.getElementById("sensorData");
  sensorDataEl.classList.add("loading");
};

// start connection
updateConnectionStatus("Connecting...", false);