#ifndef MGR_PAGES_HPP
#define MGR_PAGES_HPP

constexpr const char* ControlPanel = R"rawliteral(<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>MicroGreenKeeper - Панель управления</title>
    <style>
        :root {
            --primary: #2e7d32;
            --primary-light: #4caf50;
            --secondary: #ff9800;
            --dark: #1b5e20;
            --light: #e8f5e9;
            --warning: #f44336;
            --warning-light: #ffebee;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            margin: 0;
            padding: 20px;
            background-color: #f5f5f5;
        }
        
        .container {
            max-width: 1200px;
            margin: 0 auto;
        }
        
        .header {
            text-align: center;
            margin-bottom: 30px;
            color: var(--dark);
        }
        
        .dashboard {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }
        
        .card {
            background: white;
            border-radius: 10px;
            padding: 20px;
            box-shadow: 0 4px 6px rgba(0,0,0,0.1);
        }
        
        .card h3 {
            margin-top: 0;
            color: var(--primary);
            border-bottom: 1px solid #eee;
            padding-bottom: 10px;
        }
        
        .status-item {
            display: flex;
            justify-content: space-between;
            margin-bottom: 10px;
            padding: 8px 0;
        }
        
        .status-value {
            font-weight: bold;
        }
        
        .light-on {
            color: var(--secondary);
        }
        
        .light-off {
            color: #757575;
        }
        
        .settings-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 15px;
        }
        
        .time-input {
            display: flex;
            gap: 5px;
            align-items: center;
        }
        
        .time-input input {
            width: 60px;
            padding: 8px;
            border: 1px solid #ddd;
            border-radius: 4px;
        }
        
        .range-input {
            display: flex;
            gap: 10px;
            align-items: center;
        }
        
        .range-input input {
            width: 80px;
            padding: 8px;
            border: 1px solid #ddd;
            border-radius: 4px;
        }
        
        button {
            background-color: var(--primary);
            color: white;
            border: none;
            padding: 12px 24px;
            border-radius: 5px;
            cursor: pointer;
            font-size: 16px;
            transition: background-color 0.3s;
        }
        
        button:hover {
            background-color: var(--dark);
        }
        
        .controls {
            text-align: center;
            margin-top: 20px;
        }
        
        .last-update {
            text-align: center;
            color: #666;
            margin-top: 10px;
            font-style: italic;
        }
        
        .warning {
            background-color: var(--warning-light);
            border-left: 4px solid var(--warning);
            padding: 10px 15px;
            margin: 10px 0;
            border-radius: 4px;
            color: var(--warning);
            font-weight: bold;
        }
        
        .warning-item {
            display: flex;
            align-items: center;
            margin: 5px 0;
        }
        
        .warning-icon {
            margin-right: 8px;
            font-size: 18px;
        }
        
        .out-of-range {
            color: var(--warning);
            font-weight: bold;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🌱 MicroGreenKeeper</h1>
            <p>Панель управления системой выращивания микрозелени</p>
        </div>
        
        <div class="dashboard">
            <div class="card">
                <h3>Текущие показания</h3>
                <div class="status-item">
                    <span>Влажность агроваты:</span>
                    <span class="status-value" id="moisture">--%</span>
                </div>
                <div class="status-item">
                    <span>Температура:</span>
                    <span class="status-value" id="temperature">--°C</span>
                </div>
                <div class="status-item">
                    <span>Влажность воздуха:</span>
                    <span class="status-value" id="humidity">--%</span>
                </div>
                <div class="status-item">
                    <span>Состояние лампы:</span>
                    <span class="status-value" id="light">--</span>
                </div>
                <div class="status-item">
                    <span>Время устройства:</span>
                    <span class="status-value" id="real_time">--:--:--</span>
                </div>
                
                <div id="warnings" style="display: none;">
                    <h4 style="color: var(--warning); margin-bottom: 10px;">⚠️ Предупреждения:</h4>
                    <div id="moisture-warning" class="warning" style="display: none;">
                        <div class="warning-item">
                            <span class="warning-icon">💧</span>
                            <span>Влажность агроваты ниже минимального значения!</span>
                        </div>
                    </div>
                    <div id="temperature-warning" class="warning" style="display: none;">
                        <div class="warning-item">
                            <span class="warning-icon">🌡️</span>
                            <span>Температура вне допустимого диапазона!</span>
                        </div>
                    </div>
                    <div id="humidity-warning" class="warning" style="display: none;">
                        <div class="warning-item">
                            <span class="warning-icon">💨</span>
                            <span>Влажность воздуха вне допустимого диапазона!</span>
                        </div>
                    </div>
                </div>
            </div>
            
            <div class="card">
                <h3>Настройки освещения</h3>
                <div class="settings-grid">
                    <div>
                        <label>Включение лампы:</label>
                        <div class="time-input">
                            <input type="number" id="light_on_hours" min="0" max="23" placeholder="ч">
                            <span>:</span>
                            <input type="number" id="light_on_minutes" min="0" max="59" placeholder="м">
                            <span>:</span>
                            <input type="number" id="light_on_seconds" min="0" max="59" placeholder="с">
                        </div>
                    </div>
                    <div>
                        <label>Выключение лампы:</label>
                        <div class="time-input">
                            <input type="number" id="light_off_hours" min="0" max="23" placeholder="ч">
                            <span>:</span>
                            <input type="number" id="light_off_minutes" min="0" max="59" placeholder="м">
                            <span>:</span>
                            <input type="number" id="light_off_seconds" min="0" max="59" placeholder="с">
                        </div>
                    </div>
                </div>
            </div>
            
            <div class="card">
                <h3>Настройки параметров</h3>
                <div class="settings-grid">
                    <div>
                        <label>Минимальная влажность агроваты:</label>
                        <input type="number" id="min_moisture" min="0" max="100" placeholder="%">
                    </div>
                    <div>
                        <label>Температура (мин/макс):</label>
                        <div class="range-input">
                            <input type="number" id="temperature_min" placeholder="мин">
                            <span>-</span>
                            <input type="number" id="temperature_max" placeholder="макс">
                        </div>
                    </div>
                    <div>
                        <label>Влажность воздуха (мин/макс):</label>
                        <div class="range-input">
                            <input type="number" id="humidity_min" placeholder="мин">
                            <span>-</span>
                            <input type="number" id="humidity_max" placeholder="макс">
                        </div>
                    </div>
                </div>
            </div>
            
            <div class="card">
                <h3>Настройка времени устройства</h3>
                <div class="settings-grid">
                    <div>
                        <label>Текущее время устройства:</label>
                        <div class="time-input">
                            <input type="number" id="real_time_hours_setting" min="0" max="23" placeholder="ч">
                            <span>:</span>
                            <input type="number" id="real_time_minutes_setting" min="0" max="59" placeholder="м">
                            <span>:</span>
                            <input type="number" id="real_time_seconds_setting" min="0" max="59" placeholder="с">
                        </div>
                    </div>
                </div>
                <div style="margin-top: 15px;">
                    <button id="updateTime">Установить время</button>
                </div>
            </div>
        </div>
        
        <div class="controls">
            <button id="updateSettings">Загрузить настройки</button>
        </div>
        
        <div class="last-update" id="lastUpdate">
            Последнее обновление: --
        </div>
    </div>

    <script>
        let currentSettings = {};
        let currentData = {};

        function updateData(data) {
            currentData = data;
            
            document.getElementById('moisture').textContent = `${data.moisture}%`;
            document.getElementById('temperature').textContent = `${data.temperature}°C`;
            document.getElementById('humidity').textContent = `${data.humidity}%`;

            const lightElem = document.getElementById('light');
            lightElem.textContent = data.light ? 'ВКЛ' : 'ВЫКЛ';
            lightElem.className = data.light ? 'status-value light-on' : 'status-value light-off';

            document.getElementById('real_time').textContent = 
                `${String(data.real_time.hours).padStart(2, '0')}:${String(data.real_time.minutes).padStart(2, '0')}:${String(data.real_time.seconds).padStart(2, '0')}`;

            // Обновляем поля времени устройства
            document.getElementById('real_time_hours').value = data.real_time.hours;
            document.getElementById('real_time_minutes').value = data.real_time.minutes;
            document.getElementById('real_time_seconds').value = data.real_time.seconds;
                
            // Проверяем условия и показываем предупреждения
            checkWarnings();
            
            // Обновление времени последнего обновления
            document.getElementById('lastUpdate').textContent = 
                `Последнее обновление: ${new Date().toLocaleTimeString()}`;
        }

        function updateSettings(settings) {
            currentSettings = settings;
            
            document.getElementById('light_on_hours').value = settings.light_on.hours;
            document.getElementById('light_on_minutes').value = settings.light_on.minutes;
            document.getElementById('light_on_seconds').value = settings.light_on.seconds;

            document.getElementById('light_off_hours').value = settings.light_off.hours;
            document.getElementById('light_off_minutes').value = settings.light_off.minutes;
            document.getElementById('light_off_seconds').value = settings.light_off.seconds;

            document.getElementById('min_moisture').value = settings.min_moisture;

            document.getElementById('temperature_min').value = settings.temperature_range.min;
            document.getElementById('temperature_max').value = settings.temperature_range.max;

            document.getElementById('humidity_min').value = settings.humidity_range.min;
            document.getElementById('humidity_max').value = settings.humidity_range.max;
            
            // Проверяем условия после загрузки настроек
            checkWarnings();
        }

        function checkWarnings() {
            // Сбрасываем все предупреждения
            document.getElementById('warnings').style.display = 'none';
            document.getElementById('moisture-warning').style.display = 'none';
            document.getElementById('temperature-warning').style.display = 'none';
            document.getElementById('humidity-warning').style.display = 'none';
            
            // Проверяем, есть ли данные и настройки
            if (!currentData.moisture || !currentSettings.min_moisture) return;
            
            let hasWarnings = false;
            
            // Проверка влажности агроваты
            if (currentData.moisture < currentSettings.min_moisture) {
                document.getElementById('moisture-warning').style.display = 'block';
                document.getElementById('moisture').className = 'status-value out-of-range';
                hasWarnings = true;
            } else {
                document.getElementById('moisture').className = 'status-value';
            }
            
            // Проверка температуры
            if (currentData.temperature < currentSettings.temperature_range.min || 
                currentData.temperature > currentSettings.temperature_range.max) {
                document.getElementById('temperature-warning').style.display = 'block';
                document.getElementById('temperature').className = 'status-value out-of-range';
                hasWarnings = true;
            } else {
                document.getElementById('temperature').className = 'status-value';
            }
            
            // Проверка влажности воздуха
            if (currentData.humidity < currentSettings.humidity_range.min || 
                currentData.humidity > currentSettings.humidity_range.max) {
                document.getElementById('humidity-warning').style.display = 'block';
                document.getElementById('humidity').className = 'status-value out-of-range';
                hasWarnings = true;
            } else {
                document.getElementById('humidity').className = 'status-value';
            }
            
            // Показываем блок предупреждений, если есть хотя бы одно предупреждение
            if (hasWarnings) {
                document.getElementById('warnings').style.display = 'block';
            }
        }

        async function fetchData() {
            try {
                const response = await fetch('/api/data');
                if (!response.ok)
                    throw new Error('Ошибка сети');

                const data = await response.json();
                updateData(data);
            } catch (error) {
                console.error('Ошибка получения данных:', error);
            }
        }

        async function fetchSettings() {
            try {
                const response = await fetch('/api/settings');
                if (!response.ok)
                    throw new Error('Ошибка сети');

                const settings = await response.json();
                updateSettings(settings);
            } catch (error) {
                console.error('Ошибка получения настроек:', error);
            }
        }

        async function postSettings() {
            const settingsData = {
                light_on: {
                    hours: parseInt(document.getElementById('light_on_hours').value) || 0,
                    minutes: parseInt(document.getElementById('light_on_minutes').value) || 0,
                    seconds: parseInt(document.getElementById('light_on_seconds').value) || 0
                },
                light_off: {
                    hours: parseInt(document.getElementById('light_off_hours').value) || 0,
                    minutes: parseInt(document.getElementById('light_off_minutes').value) || 0,
                    seconds: parseInt(document.getElementById('light_off_seconds').value) || 0
                },
                min_moisture: parseInt(document.getElementById('min_moisture').value) || 0,
                temperature_range: {
                    min: parseInt(document.getElementById('temperature_min').value) || 0,
                    max: parseInt(document.getElementById('temperature_max').value) || 0
                },
                humidity_range: {
                    min: parseInt(document.getElementById('humidity_min').value) || 0,
                    max: parseInt(document.getElementById('humidity_max').value) || 0
                }
            };

            try {
                const response = await fetch('/api/settings', {
                    method: 'POST',
                    headers: {
                        'Content-Type': 'application/json',
                    },
                    body: JSON.stringify(settingsData)
                });

                if (response.ok) {
                    alert('Настройки успешно обновлены!');
                    fetchSettings();
                } else {
                    alert('Ошибка при обновлении настроек');
                }
            } catch (error) {
                console.error('Ошибка:', error);
                alert('Ошибка соединения с сервером');
            }
        }

        async function updateDeviceTime() {
            const timeData = {
                hours: parseInt(document.getElementById('real_time_hours_setting').value) || 0,
                minutes: parseInt(document.getElementById('real_time_minutes_setting').value) || 0,
                seconds: parseInt(document.getElementById('real_time_seconds_setting').value) || 0
            };

            try {
                // Предполагаем, что для установки времени используется тот же эндпоинт /api/settings
                // или специальный эндпоинт /api/time. Вам нужно выбрать подходящий для вашего бэкенда
                const response = await fetch('/api/settings', {
                    method: 'POST',
                    headers: {
                        'Content-Type': 'application/json',
                    },
                    body: JSON.stringify({real_time: timeData})
                });

                if (response.ok) {
                    alert('Время устройства успешно обновлено!');
                    fetchData(); // Обновляем данные, чтобы отобразить новое время
                } else {
                    alert('Ошибка при обновлении времени устройства');
                }
            } catch (error) {
                console.error('Ошибка:', error);
                alert('Ошибка соединения с сервером');
            }
        }

        document.addEventListener('DOMContentLoaded', function() {
            fetchData();
            fetchSettings();

            setInterval(fetchData, 1000);
            
            document.getElementById('updateSettings').addEventListener('click', postSettings);
            document.getElementById('updateTime').addEventListener('click', updateDeviceTime);
        });
    </script>
</body>
</html>)rawliteral";

#endif