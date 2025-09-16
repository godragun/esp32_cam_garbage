#pragma once

// HTML content separated from the main sketch to avoid parsing conflicts

// Login page HTML
static const char* loginPage = R"=====(
<!DOCTYPE html>
<html>
<head>
    <title>Garbage Sorting System - Login</title>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <style>
        :root {
            --bg-color: #ffffff;
            --card-bg: #f8f9fa;
            --text-color: #333333;
            --input-bg: #ffffff;
            --input-border: #dee2e6;
            --button-bg: #007bff;
            --button-hover: #0056b3;
            --shadow: rgba(0,0,0,0.1);
        }
        
        [data-theme="dark"] {
            --bg-color: #121212;
            --card-bg: #1e1e1e;
            --text-color: #ffffff;
            --input-bg: #2d2d2d;
            --input-border: #404040;
            --button-bg: #0d6efd;
            --button-hover: #0b5ed7;
            --shadow: rgba(255,255,255,0.1);
        }
        
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: var(--bg-color);
            color: var(--text-color);
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
            transition: all 0.3s ease;
        }
        
        .login-container {
            background: var(--card-bg);
            padding: 2rem;
            border-radius: 15px;
            box-shadow: 0 10px 30px var(--shadow);
            width: 100%;
            max-width: 400px;
            text-align: center;
            position: relative;
        }
        
        .theme-toggle {
            position: absolute;
            top: 15px;
            right: 15px;
            background: none;
            border: none;
            font-size: 1.5rem;
            cursor: pointer;
            color: var(--text-color);
            transition: transform 0.3s ease;
        }
        
        .theme-toggle:hover {
            transform: scale(1.1);
        }
        
        .logo {
            font-size: 2rem;
            margin-bottom: 0.5rem;
            color: var(--button-bg);
        }
        
        h1 {
            color: var(--text-color);
            margin-bottom: 0.5rem;
            font-size: 1.5rem;
        }
        
        .subtitle {
            color: #6c757d;
            margin-bottom: 2rem;
            font-size: 0.9rem;
        }
        
        .form-group {
            margin-bottom: 1.5rem;
            text-align: left;
        }
        
        label {
            display: block;
            margin-bottom: 0.5rem;
            font-weight: 500;
        }
        
        input[type="text"], input[type="password"] {
            width: 100%;
            padding: 0.75rem;
            border: 2px solid var(--input-border);
            border-radius: 8px;
            background: var(--input-bg);
            color: var(--text-color);
            font-size: 1rem;
            transition: border-color 0.3s ease;
        }
        
        input[type="text"]:focus, input[type="password"]:focus {
            outline: none;
            border-color: var(--button-bg);
        }
        
        .login-btn {
            width: 100%;
            padding: 0.75rem;
            background: var(--button-bg);
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 1rem;
            font-weight: 500;
            cursor: pointer;
            transition: background-color 0.3s ease;
        }
        
        .login-btn:hover {
            background: var(--button-hover);
        }
        
        .error {
            color: #dc3545;
            margin-top: 1rem;
            font-size: 0.9rem;
        }
        
        .features {
            margin-top: 2rem;
            padding-top: 2rem;
            border-top: 1px solid var(--input-border);
        }
        
        .feature-item {
            display: flex;
            align-items: center;
            margin-bottom: 0.5rem;
            font-size: 0.9rem;
            color: #6c757d;
        }
        
        .feature-icon {
            margin-right: 0.5rem;
        }
    </style>
    <script>
        function toggleTheme() {
            const body = document.body;
            const themeToggle = document.querySelector('.theme-toggle');
            if (body.getAttribute('data-theme') === 'dark') {
                body.removeAttribute('data-theme');
                themeToggle.textContent = 'Theme';
                localStorage.setItem('theme', 'light');
            } else {
                body.setAttribute('data-theme', 'dark');
                themeToggle.textContent = 'Theme';
                localStorage.setItem('theme', 'dark');
            }
        }
        if (localStorage.getItem('theme') === 'dark') {
            document.addEventListener('DOMContentLoaded', () => {
                document.body.setAttribute('data-theme', 'dark');
                const t = document.querySelector('.theme-toggle');
                if (t) t.textContent = 'Theme';
            });
        }
        function login(event) {
            event.preventDefault();
            const username = document.getElementById('username').value;
            const password = document.getElementById('password').value;
            const errorDiv = document.getElementById('error');
            fetch('/login', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ username, password })
            })
            .then(response => response.json())
            .then(data => {
                if (data.success) {
                    localStorage.setItem('sessionToken', data.token);
                    window.location.href = '/dashboard';
                } else {
                    errorDiv.textContent = 'Invalid username or password';
                }
            })
            .catch(() => {
                errorDiv.textContent = 'Login failed. Please try again.';
            });
        }
    </script>
</head>
<body>
    <div class="login-container">
        <button class="theme-toggle" onclick="toggleTheme()">Theme</button>
        <div class="logo">Garbage Sorting</div>
        <h1>Garbage Sorting System</h1>
        <p class="subtitle">Intelligent Waste Management & Recycling</p>
        <form id="loginForm" onsubmit="login(event)">
            <div class="form-group">
                <label for="username">Username</label>
                <input type="text" id="username" name="username" required>
            </div>
            <div class="form-group">
                <label for="password">Password</label>
                <input type="password" id="password" name="password" required>
            </div>
            <button type="submit" class="login-btn">Login</button>
            <div id="error" class="error"></div>
        </form>
        <div class="features">
            <div class="feature-item"><span class="feature-icon"></span><span>Real-time Camera Monitoring</span></div>
            <div class="feature-item"><span class="feature-icon"></span><span>AI-Powered Object Detection</span></div>
            <div class="feature-item"><span class="feature-icon"></span><span>Servo Motor Control</span></div>
            <div class="feature-item"><span class="feature-icon"></span><span>Interactive AI Assistant</span></div>
        </div>
    </div>
</body>
</html>
)=====";

// Main dashboard HTML
static const char* dashboardPage = R"=====(
<!DOCTYPE html>
<html>
<head>
    <title>Garbage Sorting Dashboard</title>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <style>
        :root {
            --bg-color: #f5f5f5;
            --card-bg: #ffffff;
            --text-color: #333333;
            --nav-bg: #2c3e50;
            --nav-text: #ffffff;
            --button-bg: #3498db;
            --button-hover: #2980b9;
            --success-color: #27ae60;
            --warning-color: #f39c12;
            --danger-color: #e74c3c;
        }
        [data-theme="dark"] {
            --bg-color: #1a1a1a;
            --card-bg: #2d2d2d;
            --text-color: #ffffff;
            --nav-bg: #1c1c1c;
            --nav-text: #ffffff;
            --button-bg: #3498db;
            --button-hover: #2980b9;
        }
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: var(--bg-color); color: var(--text-color); transition: all 0.3s ease; }
        .nav { background: var(--nav-bg); padding: 1rem; display: flex; justify-content: space-between; align-items: center; color: var(--nav-text); }
        .nav-title { font-size: 1.5rem; font-weight: bold; }
        .nav-controls { display: flex; gap: 1rem; align-items: center; }
        .theme-toggle, .logout-btn { background: none; border: 1px solid var(--nav-text); color: var(--nav-text); padding: 0.5rem 1rem; border-radius: 5px; cursor: pointer; transition: all 0.3s ease; }
        .theme-toggle:hover, .logout-btn:hover { background: var(--nav-text); color: var(--nav-bg); }
        .container { max-width: 1200px; margin: 0 auto; padding: 2rem; }
        .tabs { display: flex; background: var(--card-bg); border-radius: 10px; margin-bottom: 2rem; overflow: hidden; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        .tab { flex: 1; padding: 1rem; text-align: center; cursor: pointer; transition: all 0.3s ease; border: none; background: var(--card-bg); color: var(--text-color); }
        .tab.active { background: var(--button-bg); color: white; }
        .tab:hover:not(.active) { background: var(--button-hover); color: white; }
        .tab-content { display: none; background: var(--card-bg); border-radius: 10px; padding: 2rem; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        .tab-content.active { display: block; }
        .camera-section { display: grid; grid-template-columns: 1fr 1fr; gap: 2rem; margin-bottom: 2rem; }
        .camera-feed { background: #000; border-radius: 10px; height: 480px; display: flex; align-items: center; justify-content: center; color: white; position: relative; overflow: hidden; }
        .camera-feed img { width: 100%; height: 100%; object-fit: cover; border: 0; display: block; }
        .object-info { background: var(--card-bg); border-radius: 10px; padding: 1.5rem; }
        .info-cards { display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 1rem; margin-bottom: 2rem; }
        .info-card { background: var(--card-bg); border-radius: 10px; padding: 1.5rem; text-align: center; box-shadow: 0 2px 10px rgba(0,0,0,0.1); cursor: pointer; transition: transform 0.3s ease; }
        .info-card:hover { transform: translateY(-5px); }
        .info-card img { width: 60px; height: 60px; margin-bottom: 1rem; border-radius: 50%; }
        .servo-controls { display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 1rem; }
        .servo-control { background: var(--card-bg); border-radius: 10px; padding: 1.5rem; }
        .slider { width: 100%; margin: 1rem 0; }
        .chat-container { height: 400px; display: flex; flex-direction: column; }
        .chat-messages { flex: 1; border: 1px solid #ddd; border-radius: 10px; padding: 1rem; overflow-y: auto; margin-bottom: 1rem; background: var(--bg-color); }
        .chat-input-container { display: flex; gap: 0.5rem; }
        .chat-input { flex: 1; padding: 0.75rem; border: 1px solid #ddd; border-radius: 5px; background: var(--card-bg); color: var(--text-color); }
        .send-btn { padding: 0.75rem 1.5rem; background: var(--button-bg); color: white; border: none; border-radius: 5px; cursor: pointer; }
        .message { margin-bottom: 1rem; padding: 0.5rem; border-radius: 5px; }
        .user-message { background: var(--button-bg); color: white; text-align: right; }
        .ai-message { background: #ecf0f1; color: #333; }
        .settings-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 2rem; }
        .setting-group { background: var(--card-bg); border-radius: 10px; padding: 1.5rem; }
        @media (max-width: 768px) {
            .camera-section { grid-template-columns: 1fr; }
            .container { padding: 1rem; }
            .tabs { flex-direction: column; }
        }
    </style>
    <script>
        function openTab(evt, tabName) {
            var i, tabcontent, tablinks;
            tabcontent = document.getElementsByClassName("tab-content");
            for (i = 0; i < tabcontent.length; i++) tabcontent[i].classList.remove("active");
            tablinks = document.getElementsByClassName("tab");
            for (i = 0; i < tablinks.length; i++) tablinks[i].classList.remove("active");
            document.getElementById(tabName).classList.add("active");
            evt.currentTarget.classList.add("active");
        }
        function toggleTheme() {
            const body = document.body;
            const themeToggle = document.querySelector('.theme-toggle');
            if (body.getAttribute('data-theme') === 'dark') {
                body.removeAttribute('data-theme');
                themeToggle.textContent = '🌙';
                localStorage.setItem('theme', 'light');
            } else {
                body.setAttribute('data-theme', 'dark');
                themeToggle.textContent = '☀️';
                localStorage.setItem('theme', 'dark');
            }
        }
        if (localStorage.getItem('theme') === 'dark') {
            document.addEventListener('DOMContentLoaded', () => {
                document.body.setAttribute('data-theme', 'dark');
                const t = document.querySelector('.theme-toggle');
                if (t) t.textContent = '☀️';
            });
        }
        function updateServo(val, servo) {
            const v = document.getElementById("val" + servo);
            if (v) v.innerText = val;
            fetch("/set?servo=" + servo + "&angle=" + val);
        }
        function logout() {
            localStorage.removeItem('sessionToken');
            fetch('/logout', { method: 'POST' }).then(() => { window.location.href = '/'; });
        }
        const recyclingInfo = {
            wood: "Wood can be recycled to create biomass fuel, mulch, compost, animal bedding, and composite materials like particleboard and MDF. Premium wood can be salvaged for new furniture and flooring.",
            metal: "Metal nails can be recycled as scrap metal and melted down in electric arc furnaces. They must be properly separated from other materials and secured in containers due to their sharp nature.",
            plastic: "Plastic bottles are sorted, cleaned, and shredded into flakes, then melted into pellets for making new products like clothing, carpets, automotive parts, and new containers.",
            aluminum: "Aluminum is infinitely recyclable, retaining properties through multiple cycles. Used for new cans, building materials, automotive parts, and aircraft components."
        };
        function showInfo(material) {
            const nameEl = document.getElementById('objectName');
            const infoEl = document.getElementById('recyclingInfo');
            if (nameEl) nameEl.textContent = material.charAt(0).toUpperCase() + material.slice(1) + ' Detected';
            if (infoEl) infoEl.textContent = recyclingInfo[material];
        }
        function sendMessage() {
            const input = document.getElementById('chatInput');
            const message = input.value.trim();
            if (!message) return;
            const chatMessages = document.getElementById('chatMessages');
            const userMsg = document.createElement('div');
            userMsg.className = 'message user-message';
            userMsg.textContent = message;
            chatMessages.appendChild(userMsg);
            input.value = '';
            setTimeout(() => {
                const aiMsg = document.createElement('div');
                aiMsg.className = 'message ai-message';
                aiMsg.textContent = getAIResponse(message);
                chatMessages.appendChild(aiMsg);
                chatMessages.scrollTop = chatMessages.scrollHeight;
            }, 1000);
            chatMessages.scrollTop = chatMessages.scrollHeight;
        }
        function getAIResponse(message) {
            const responses = {
                'wood': 'Wood waste can be transformed into various valuable products including biomass fuel, compost, and building materials. It helps reduce landfill waste and supports sustainable forestry.',
                'plastic': 'Plastic bottles should be cleaned before recycling. They can be turned into fleece clothing, carpets, and new containers. Always check the recycling number on the bottom.',
                'metal': 'Metal recycling saves energy and natural resources. Steel and aluminum can be recycled indefinitely without losing quality. Sort metals by type for best results.',
                'aluminum': 'Aluminum recycling uses 95% less energy than producing new aluminum. Cans can be back on shelves within 60 days of recycling.',
                'default': 'I can help you with recycling questions! Ask me about specific materials like wood, plastic, metal, or aluminum, or about the sorting system operation.'
            };
            const lowerMessage = message.toLowerCase();
            for (let key in responses) {
                if (lowerMessage.includes(key)) return responses[key];
            }
            return responses.default;
        }
        document.addEventListener('DOMContentLoaded', () => {
            const chatInput = document.getElementById('chatInput');
            if (chatInput) chatInput.addEventListener('keypress', function(e) { if (e.key === 'Enter') sendMessage(); });
        });
        function updateCameraIp() {
            const newIp = document.getElementById('cameraIp').value;
            const img = document.getElementById('cameraFeed');
            if (img) img.src = `http://${newIp}:81/stream`;
            fetch('/updateCamera', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ip: newIp }) });
        }
        let uptime = 0;
        setInterval(() => {
            uptime++;
            const up = document.getElementById('uptime');
            if (up) up.textContent = uptime;
        }, 60000);
        window.onload = function() {
            const token = localStorage.getItem('sessionToken');
            if (!token) window.location.href = '/';
        };
    </script>
</head>
<body>
    <nav class="nav">
        <div class="nav-title">Garbage Sorting System</div>
        <div class="nav-controls">
            <button class="theme-toggle" onclick="toggleTheme()">Theme</button>
            <button class="logout-btn" onclick="logout()">Logout</button>
        </div>
    </nav>
    <div class="container">
        <div class="tabs">
            <button class="tab active" onclick="openTab(event, 'monitoring')">Monitoring</button>
            <button class="tab" onclick="openTab(event, 'controls')">Controls</button>
            <button class="tab" onclick="openTab(event, 'ai-chat')">AI Chat</button>
            <button class="tab" onclick="openTab(event, 'settings')">Settings</button>
        </div>
        <div id="monitoring" class="tab-content active">
            <div class="camera-section">
                <div class="camera-feed">
                    <img id="cameraFeed" src="http://%CAMERA_IP%:81/stream" alt="Camera Feed Unavailable">
                </div>
                <div class="object-info">
                    <h3>Object Detection Results</h3>
                    <div id="detectionResults">
                        <p>Scanning for objects...</p>
                        <div id="objectName">No object detected</div>
                        <div id="recyclingInfo">Place an object in front of the camera</div>
                    </div>
                </div>
            </div>
            <div class="info-cards">
                <div class="info-card" onclick="showInfo('wood')"><h3>Wood</h3><p>Click for recycling info</p></div>
                <div class="info-card" onclick="showInfo('metal')"><h3>Metal Nails</h3><p>Click for recycling info</p></div>
                <div class="info-card" onclick="showInfo('plastic')"><h3>Plastic Bottle</h3><p>Click for recycling info</p></div>
                <div class="info-card" onclick="showInfo('aluminum')"><h3>Aluminum Tin</h3><p>Click for recycling info</p></div>
            </div>
        </div>
        <div id="controls" class="tab-content">
            <h2>Servo Motor Controls</h2>
            <div class="servo-controls">
                <div class="servo-control"><h3>Servo 1 - Sorter Arm</h3><p>Angle: <span id="val1">90</span>°</p><input type="range" min="0" max="180" value="90" class="slider" id="s1" oninput="updateServo(this.value, 1)"></div>
                <div class="servo-control"><h3>Servo 2 - Conveyor</h3><p>Angle: <span id="val2">90</span>°</p><input type="range" min="0" max="180" value="90" class="slider" id="s2" oninput="updateServo(this.value, 2)"></div>
                <div class="servo-control"><h3>Servo 3 - Gate Control</h3><p>Angle: <span id="val3">90</span>°</p><input type="range" min="0" max="180" value="90" class="slider" id="s3" oninput="updateServo(this.value, 3)"></div>
                <div class="servo-control"><h3>Servo 4 - Backup Sorter</h3><p>Angle: <span id="val4">90</span>°</p><input type="range" min="0" max="180" value="90" class="slider" id="s4" oninput="updateServo(this.value, 4)"></div>
            </div>
        </div>
        <div id="ai-chat" class="tab-content">
            <h2>AI Assistant</h2>
            <p>Ask questions about recycling, waste management, or system operation.</p>
            <div class="chat-container">
                <div class="chat-messages" id="chatMessages">
                    <div class="message ai-message">Hello! I'm your AI assistant for the Garbage Sorting System. Ask me anything about recycling or how to use this system!</div>
                </div>
                <div class="chat-input-container"><input type="text" class="chat-input" id="chatInput" placeholder="Ask me about recycling..."><button class="send-btn" onclick="sendMessage()">Send</button></div>
            </div>
        </div>
        <div id="settings" class="tab-content">
            <h2>System Settings</h2>
            <div class="settings-grid">
                <div class="setting-group"><h3>Camera Settings</h3><label>Camera IP Address:</label><input type="text" value="%CAMERA_IP%" id="cameraIp"><button onclick="updateCameraIp()">Update</button></div>
                <div class="setting-group"><h3>Detection Settings</h3><label>Detection Threshold:</label><input type="range" min="0.1" max="1.0" step="0.1" value="0.5"><label>Auto-sort Enabled:</label><input type="checkbox" checked></div>
                <div class="setting-group"><h3>System Info</h3><p>Version: 1.0.0</p><p>Status: <span style="color: var(--success-color);">Online</span></p><p>Uptime: <span id="uptime">0</span> minutes</p></div>
            </div>
        </div>
    </div>
</body>
</html>
)=====";


