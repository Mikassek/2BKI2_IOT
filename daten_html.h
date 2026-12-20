const char daten_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">

<head>
	<meta charset="utf-8">
	<meta name="viewport" content="width=device-width, initial-scale=1.0">
	<meta name="description" content="ESP32 Webserver">
	<link rel="stylesheet" href="style.css">
	<!-- JavaScript für das asychrone dynamische Nachladen von Inhalten -->
	<script>
		setInterval(loadDoc, 1000);
		function loadDoc() {
			var xhttp = new XMLHttpRequest();
			xhttp.onreadystatechange = function () {
				if (this.readyState == 4 && this.status == 200) { document.body.innerHTML = this.responseText }
			};
			xhttp.open("GET", "/daten.html", true);
			xhttp.send();
		}        
    </script>
	<title>ESP32 Webserver</title>
</head>

<body>
	<header>
		<h1>ESP32 Webserver</h1>
	</header>
	<nav id="navigation">
		<ul>
			<li><a href="index.html">Startseite</a></li>
			<li><a aria-current="page"><strong>Daten</strong></a></li>
			<li><a href="steuerung.html">Steuerung</a></li>
		</ul>
	</nav>

	<main>
		<h1>Daten</h1>
		<fieldset>
			<legend>Systemdaten</legend>
			<p>Sytemlaufzeit des ESP32: %SYSTEMZEIT% Sekunden</p>
			<p>Sytemltemperatur des ESP32: %TEMPERATUR% °C</p>
		</fieldset>
		<fieldset>
  		<legend>Sensordaten</legend>
  		<p>Potentiometer: %POTI% (0-4095)</p>
  		<p>Touchsensor: %TOUCH%</p>
		</fieldset>
	</main>

	<footer>
		<p>HSS Wiesloch - TGI</p>
	</footer>

</body>

</html>
)rawliteral";