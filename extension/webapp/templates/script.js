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
    longitude: parseFloat(eventData[2]),
    gasStatus: parseInt(eventData[3])
  };

  // Update message count and timestamp
  document.getElementById("messageCount").textContent = messageCount;
  document.getElementById("lastUpdate").textContent = formatTime(timestamp);
  
  console.log("Received data:", data);
};

evtSource.onerror = (error) => {
  updateConnectionStatus("Connection Error", false);
  console.error("EventSource error:", error);
};

// Initialize connection
updateConnectionStatus("Connecting...", false);