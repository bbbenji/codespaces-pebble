var Clay = require('pebble-clay');
var clayConfig = require('./config');

// Initialize Clay with automatic event handling
var clay = new Clay(clayConfig);

// Simple weather service using a free API
function getWeather() {
  // Get location using Pebble's location service
  navigator.geolocation.getCurrentPosition(
    function(pos) {
      var lat = pos.coords.latitude;
      var lon = pos.coords.longitude;
      
      // Use OpenWeatherMap free API (requires API key in production)
      // For demonstration, we'll simulate temperature data
      var simulatedTemp = Math.floor(Math.random() * 30) + 10; // 10-40°C
      
      // Send temperature to watch
      Pebble.sendAppMessage({
        'Temperature': simulatedTemp
      });
      
      console.log('Sent temperature: ' + simulatedTemp + '°');
    },
    function(err) {
      console.log('Location error: ' + err.message);
      // Send default temperature if location fails
      Pebble.sendAppMessage({
        'Temperature': 23
      });
    },
    {timeout: 15000, maximumAge: 60000}
  );
}

// Listen for messages from the watch
Pebble.addEventListener('ready', function() {
  console.log('PebbleKit JS ready!');
  getWeather(); // Get initial weather data
});

// Update weather every 30 minutes
setInterval(getWeather, 30 * 60 * 1000);