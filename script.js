// Application State
let vehicles = [];
let bookings = [];

// DOM Elements
const typeSelect = document.getElementById('v-type');
const dynamicFieldsContainer = document.getElementById('dynamic-fields');
const errorMsg = document.getElementById('v-error');
const fleetList = document.getElementById('fleet-list');
const vehicleSelect = document.getElementById('b-vehicle');
const historyList = document.getElementById('history-list');
const totalRevenueEl = document.getElementById('total-revenue');
const bookingResult = document.getElementById('b-result');

// 1. Setup Dynamic Fields based on Type
function renderDynamicFields() {
    const type = typeSelect.value;
    let html = '';

    if (type === 'Car') {
        html = `
            <div class="form-group mb-4">
                <label for="v-seats">Number of Seats</label>
                <input type="number" id="v-seats" class="modern-input" min="1" value="4">
            </div>
            <div class="form-group checkbox-wrapper" style="padding-top: 10px;">
                <label class="toggle-switch">
                    <input type="checkbox" id="v-ac">
                    <span class="slider"></span>
                </label>
                <span class="toggle-label">AC Included?</span>
            </div>
        `;
    } else if (type === 'Bike') {
        html = `
            <div class="form-group checkbox-wrapper mb-4" style="padding-top: 10px;">
                <label class="toggle-switch">
                    <input type="checkbox" id="v-helmet">
                    <span class="slider"></span>
                </label>
                <span class="toggle-label">Helmet Provided?</span>
            </div>
            <div class="form-group checkbox-wrapper" style="padding-top: 10px;">
                <label class="toggle-switch">
                    <input type="checkbox" id="v-electric">
                    <span class="slider"></span>
                </label>
                <span class="toggle-label">Is Electric?</span>
            </div>
        `;
    } else if (type === 'Truck') {
        html = `
            <div class="form-group mb-4">
                <label for="v-payload">Payload Capacity (tons)</label>
                <input type="number" id="v-payload" class="modern-input" min="0.1" step="0.1" value="5">
            </div>
            <div class="form-group checkbox-wrapper" style="padding-top: 10px;">
                <label class="toggle-switch">
                    <input type="checkbox" id="v-refrigerated">
                    <span class="slider"></span>
                </label>
                <span class="toggle-label">Refrigerated?</span>
            </div>
        `;
    }

    dynamicFieldsContainer.innerHTML = html;
}

// 2. Add Vehicle
function addVehicle() {
    const name = document.getElementById('v-name').value.trim();
    const rent = parseFloat(document.getElementById('v-rent').value);
    const type = typeSelect.value;

    if (!name || isNaN(rent) || rent <= 0) {
        errorMsg.textContent = 'Please enter a valid name and rent per day.';
        return;
    }

    errorMsg.textContent = ''; // clear error

    let specs = {};
    if (type === 'Car') {
        specs = {
            seats: document.getElementById('v-seats').value,
            ac: document.getElementById('v-ac').checked
        };
    } else if (type === 'Bike') {
        specs = {
            helmet: document.getElementById('v-helmet').checked,
            electric: document.getElementById('v-electric').checked
        };
    } else if (type === 'Truck') {
        specs = {
            payload: document.getElementById('v-payload').value,
            refrigerated: document.getElementById('v-refrigerated').checked
        };
    }

    const newVehicle = {
        id: Date.now(),
        name,
        rent,
        type,
        specs
    };

    vehicles.push(newVehicle);
    
    // Reset Form Inputs
    document.getElementById('v-name').value = '';
    document.getElementById('v-rent').value = '';
    renderDynamicFields(); 
    
    updateUI();
}

// 3. Remove Vehicle
function removeVehicle(id) {
    vehicles = vehicles.filter(v => v.id !== id);
    updateUI();
}

// 4. Render Fleet UI
function renderFleet() {
    fleetList.innerHTML = '';
    
    if (vehicles.length === 0) {
        fleetList.innerHTML = '<tr><td colspan="5" style="text-align: center; color: var(--text-secondary);">No vehicles in fleet.</td></tr>';
        return;
    }

    vehicles.forEach(v => {
        let specStr = '';
        if (v.type === 'Car') specStr = `${v.specs.seats} Seats, ${v.specs.ac ? 'AC' : 'Non-AC'}`;
        if (v.type === 'Bike') specStr = `${v.specs.helmet ? 'Helmet' : 'No Helmet'}, ${v.specs.electric ? 'Electric' : 'Petrol'}`;
        if (v.type === 'Truck') specStr = `${v.specs.payload} tons, ${v.specs.refrigerated ? 'Refrigerated' : 'Standard'}`;

        const tr = document.createElement('tr');
        tr.innerHTML = `
            <td>${v.name}</td>
            <td><span style="background: var(--bg-secondary); padding: 4px 8px; border-radius: 6px; font-size: 0.85rem;">${v.type}</span></td>
            <td class="font-bold">₹${v.rent}</td>
            <td><small style="color: var(--text-secondary);">${specStr}</small></td>
            <td><button class="btn-danger" onclick="removeVehicle(${v.id})">Delete</button></td>
        `;
        fleetList.appendChild(tr);
    });
}

// Helper to update Booking Dropdown
function renderBookingDropdown() {
    vehicleSelect.innerHTML = vehicles.length > 0 ? '' : '<option value="">-- No Vehicles Available --</option>';
    vehicles.forEach((v, index) => {
        const option = document.createElement('option');
        option.value = index; 
        option.textContent = `${v.name} (${v.type} - ₹${v.rent}/day)`;
        vehicleSelect.appendChild(option);
    });
}

// 5. Calculate Rent Core Logic
function calculateRent(vehicle, days, isWeekend) {
    const basePrice = vehicle.rent * days;
    let discount = 0;
    
    if (days > 5) {
        discount = basePrice * 0.10;
    }

    let weekendExtra = isWeekend ? 200 : 0; 
    
    let typeExtra = 0;
    if (vehicle.type === 'Car') typeExtra = 300;
    else if (vehicle.type === 'Bike') typeExtra = -100;
    else if (vehicle.type === 'Truck') typeExtra = 600;

    let totalExtra = weekendExtra + typeExtra;

    let finalTotal = basePrice - discount + totalExtra;
    
    if (finalTotal < 0) finalTotal = 0;

    return {
        basePrice,
        discount,
        totalExtra,
        finalTotal
    };
}

// 6. Handle Booking Flow
function handleBooking() {
    const selectedIdx = vehicleSelect.value;
    const days = parseInt(document.getElementById('b-days').value);
    const isWeekend = document.getElementById('b-weekend').checked;

    if (selectedIdx === '' || isNaN(days) || days <= 0) {
        alert('Please select a vehicle and enter a valid number of days.');
        return;
    }

    const vehicle = vehicles[selectedIdx];
    
    const { basePrice, discount, totalExtra, finalTotal } = calculateRent(vehicle, days, isWeekend);

    document.getElementById('res-base').textContent = basePrice.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });
    document.getElementById('res-discount').textContent = discount.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });
    document.getElementById('res-extra').textContent = totalExtra.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });
    document.getElementById('res-total').textContent = finalTotal.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });
    
    bookingResult.classList.remove('hidden');

    const newBooking = {
        vehicleName: vehicle.name,
        type: vehicle.type,
        days,
        weekend: isWeekend ? 'Yes' : 'No',
        total: finalTotal
    };

    bookings.push(newBooking);
    
    document.getElementById('b-days').value = '';
    document.getElementById('b-weekend').checked = false;

    renderHistory();
}

// 7. Render History
function renderHistory() {
    historyList.innerHTML = '';
    let totalRev = 0;
    const revByVehicle = {};

    if (bookings.length === 0) {
        historyList.innerHTML = '<tr><td colspan="5" style="text-align: center; color: var(--text-secondary);">No bookings yet.</td></tr>';
        const revList = document.getElementById('revenue-by-vehicle-list');
        if (revList) revList.innerHTML = '';
        totalRevenueEl.textContent = '0.00';
        return;
    }

    bookings.forEach(b => {
        const tr = document.createElement('tr');
        tr.innerHTML = `
            <td>${b.vehicleName}</td>
            <td><span style="background: var(--bg-secondary); padding: 4px 8px; border-radius: 6px; font-size: 0.85rem;">${b.type}</span></td>
            <td>${b.days}</td>
            <td>${b.weekend}</td>
            <td class="font-bold"><span class="text-gradient">₹${b.total.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 })}</span></td>
        `;
        historyList.appendChild(tr);
        totalRev += b.total;

        if (!revByVehicle[b.vehicleName]) {
            revByVehicle[b.vehicleName] = 0;
        }
        revByVehicle[b.vehicleName] += b.total;
    });

    totalRevenueEl.textContent = totalRev.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 });
    
    const revList = document.getElementById('revenue-by-vehicle-list');
    if (revList) {
        revList.innerHTML = '';
        for (const [vName, vTotal] of Object.entries(revByVehicle)) {
            const li = document.createElement('li');
            li.innerHTML = `<span>${vName}</span> <span class="font-bold text-gradient">₹${vTotal.toLocaleString('en-IN', { minimumFractionDigits: 2, maximumFractionDigits: 2 })}</span>`;
            revList.appendChild(li);
        }
    }
}

// 8. Switch Tab logic
function switchTab(tabId) {
    document.querySelectorAll('.nav-btn').forEach(btn => btn.classList.remove('active'));
    document.querySelector(`.nav-btn[onclick="switchTab('${tabId}')"]`).classList.add('active');
    
    document.querySelectorAll('.tab-content').forEach(panel => panel.classList.remove('active'));
    document.getElementById(`${tabId}-panel`).classList.add('active');
}

// Trigger UI update
function updateUI() {
    renderFleet();
    renderBookingDropdown();
    bookingResult.classList.add('hidden');
}

// Listeners
typeSelect.addEventListener('change', renderDynamicFields);

// Init
renderDynamicFields();
updateUI();
renderHistory();
