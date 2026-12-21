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
				<p>Rote LED:
				<button type="submit" name="led_rot" value="1">EIN</button>
				<button type="submit" name="led_rot" value="0">AUS</button></p>
				<p>Blaue LED:
				<button type="submit" name="led_blau" value="1">EIN</button>
				<button type="submit" name="led_blau" value="0">AUS</button></p>
			</fieldset>
		</form>

		<form id="form2" method="post">
			<fieldset>
				<legend>RGB-LED:</legend>
				<p>Rot: <output id="r">0</output>
				<input name="rgb_rot" type="range" min="0" max="255" value="0" oninput="r.value=this.value" onchange="this.form.submit()"></p>
				<p>Grün: <output id="g">0</output>
				<input name="rgb_gruen" type="range" min="0" max="255" value="0" oninput="g.value=this.value" onchange="this.form.submit()"></p>
				<p>Blau: <output id="b">0</output>
				<input name="rgb_blau" type="range" min="0" max="255" value="0" oninput="b.value=this.value" onchange="this.form.submit()"></p>
			</fieldset>
		</form>

		<form id="form3" method="post">
			<fieldset>
				<legend>Nachricht:</legend>
				<input type="text" name="nachricht">
				<button type="submit">Senden</button>
			</fieldset>
		</form>
	</main>

	<footer>
		<p>HSS Wiesloch - 2BKI2</p>
	</footer>

</body>

</html>
)rawliteral";