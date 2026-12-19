const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">

<head>
	<meta charset="utf-8">
	<meta name="viewport" content="width=device-width, initial-scale=1.0">
	<meta name="description" content="ESP32 Webserver">
	<link rel="stylesheet" href="style.css">
	<title>ESP32 Webserver</title>
</head>

<body>
	<header>
		<h1>ESP32 Webserver</h1>
	</header>
	<nav id="navigation">
		<ul>
			<li><a aria-current="page"><strong>Startseite</strong></a></li>
			<li><a href="daten.html">Daten</a></li>
			<li><a href="steuerung.html">Steuerung</a></li>
		</ul>
	</nav>

	<main>
		<h1>Startseite</h1>
		<p>Hallo, hier ist eine statische Webseite.</p>
	</main>

	<footer>
		<p>HSS Wiesloch - TGI</p>
	</footer>

</body>

</html>
)rawliteral";