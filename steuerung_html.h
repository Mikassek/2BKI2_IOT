const char steuerung_html[] PROGMEM = R"rawliteral(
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
			<li><a href="index.html">Startseite</a></li>
			<li><a href="daten.html">Daten</a></li>
			<li><a aria-current="page"><strong>Steuerung</strong></a></li>
		</ul>
	</nav>

	<main>
		<h1>Steuerung</h1>
		<form id="form1" method="post">
			<fieldset>
				<legend>LED-Steuerung:</legend>
				<p>Hier kann die Onboard-LED ein- und ausgeschalten werden.</p>
				<button type="submit" name="led" value="1">EIN</button>
				<button type="submit" name="led" value="0">AUS</button>
				<button type="submit" name="led2" value="1">EIN</button>
				<button type="submit" name="led2" value="0">AUS</button>
			</fieldset>
		</form>
	</main>

	<footer>
		<p>HSS Wiesloch - TGI</p>
	</footer>

</body>

</html>
)rawliteral";