const char style_css[] PROGMEM = R"rawliteral(
body {
	max-width: 50em;
	margin: 1em auto;
	background: #fff;	
	color: #333; 
	font: normal 1em Arial, sans-serif;           
}

header {
	margin: 1em 0 1em 0;	
	background: #777;  			 
	padding: 1em 1em 1em 1em;
	border-radius: 3px;
	color: #fff;
}

#navigation ul {
    list-style-type: none;
}

#navigation li a {
    border-bottom: 1px solid #4e7a92;
	width: 5em; 
	float: left;
	margin: 1em;
    padding: 1em 35px;
}

header h1 {			/*Die Angaben für h1 müssen mit einem genauen Selektor überschrieben werden. */
	color: white; 
	border-left: 0;
}

h1,
h2 {
	font-family: Arial, 'Helvetica Neue', Helvetica, sans-serif; 
	padding-left: 1em; 
	color: #666; 
	border-left:5px solid #4e68AD;
}

a 	{ 
	color: #4e7a92; 
	text-decoration: none; 
}

a:hover{ 
	color: white; 
	text-decoration: none; 
	background-color: #4e7a92;	
}

main {
	margin: 1em 0 1em 0;
	padding: 1em;
	background-color: #8abbd6;
	border-radius: 3px;
	clear: both;
}

footer {
	margin: 1em 0 1em 0;	
	background: #777;  			 
	padding: 0.1em 1em 0.1em 1em;
	border-radius: 3px;
	text-align: right;
	color: white;
}
)rawliteral";
