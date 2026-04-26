// --- OOP Data Models (Strict ES6) ---

class Person {
    #id;
    #name;

    constructor(id, name) {
        this.#id = id;
        this.#name = name;
    }

    getId() {
        return this.#id;
    }

    getName() {
        return this.#name;
    }
}

class Voter extends Person {
    #hasVoted;

    constructor(id, name, hasVoted = false) {
        super(id, name);
        this.#hasVoted = hasVoted;
    }

    castVote(candidate) {
        if (!this.#hasVoted) {
            candidate.addVote();
            this.#hasVoted = true;
            return true;
        }
        return false;
    }

    getVotingStatus() {
        return this.#hasVoted;
    }

    // Serialization helper since private fields are ignored by JSON.stringify
    toJSON() {
        return {
            id: this.getId(),
            name: this.getName(),
            hasVoted: this.#hasVoted
        };
    }
}

class Candidate extends Person {
    #voteCount;

    constructor(id, name, voteCount = 0) {
        super(id, name);
        this.#voteCount = voteCount;
    }

    addVote() {
        this.#voteCount++;
    }

    getVoteCount() {
        return this.#voteCount;
    }

    toJSON() {
        return {
            id: this.getId(),
            name: this.getName(),
            voteCount: this.#voteCount
        };
    }
}

class Election {
    #voters;
    #candidates;
    #isClosed;

    constructor() {
        this.#voters = [];
        this.#candidates = [];
        this.#isClosed = false;
        this.loadData();

        // Add fake Indian candidates
        if (this.#candidates.length === 0) {
            this.addCandidate("C001", "Narendra Modi");
            this.addCandidate("C002", "Rahul Gandhi");
            this.addCandidate("C003", "Arvind Kejriwal");
            this.addCandidate("C004", "Mamata Banerjee");
        }
    }

    getVoters() {
        return this.#voters;
    }

    getCandidates() {
        return this.#candidates;
    }

    isClosed() {
        return this.#isClosed;
    }

    toggleStatus() {
        this.#isClosed = !this.#isClosed;
        this.saveData();
        return this.#isClosed;
    }

    addVoter(id, name) {
        if (this.#voters.some(v => v.getId() === id)) {
            return { success: false, message: "Voter ID already exists." };
        }
        this.#voters.push(new Voter(id, name));
        this.saveData();
        return { success: true, message: "Voter registered successfully." };
    }

    addCandidate(id, name) {
        if (this.#candidates.some(c => c.getId() === id)) {
            return { success: false, message: "Candidate ID already exists." };
        }
        this.#candidates.push(new Candidate(id, name));
        this.saveData();
        return { success: true, message: "Candidate added successfully." };
    }

    castVote(voterId, candidateId) {
        if (this.#isClosed) {
            return { success: false, message: "Election is closed. Voting is not allowed." };
        }

        const voter = this.#voters.find(v => v.getId() === voterId);
        const candidate = this.#candidates.find(c => c.getId() === candidateId);

        if (!voter) return { success: false, message: "Invalid Voter ID." };
        if (!candidate) return { success: false, message: "Invalid Candidate selected." };
        if (voter.getVotingStatus()) return { success: false, message: "You have already cast your vote." };

        voter.castVote(candidate);
        this.saveData();
        return { success: true, message: "Your vote has been cast securely." };
    }

    getResults() {
        // Return a copy sorted by vote count descending
        return [...this.#candidates].sort((a, b) => b.getVoteCount() - a.getVoteCount());
    }

    declareWinner() {
        const results = this.getResults();
        if (results.length === 0) return null;
        if (results[0].getVoteCount() === 0) return []; // No votes cast yet

        const highestVotes = results[0].getVoteCount();
        return results.filter(c => c.getVoteCount() === highestVotes);
    }

    saveData() {
        localStorage.setItem('vs_voters', JSON.stringify(this.#voters.map(v => v.toJSON())));
        localStorage.setItem('vs_candidates', JSON.stringify(this.#candidates.map(c => c.toJSON())));
        localStorage.setItem('vs_status', JSON.stringify(this.#isClosed));
    }

    loadData() {
        const savedVoters = localStorage.getItem('vs_voters');
        const savedCandidates = localStorage.getItem('vs_candidates');
        const savedStatus = localStorage.getItem('vs_status');

        if (savedVoters) {
            const parsed = JSON.parse(savedVoters);
            this.#voters = parsed.map(v => new Voter(v.id, v.name, v.hasVoted));
        }
        if (savedCandidates) {
            const parsed = JSON.parse(savedCandidates);
            this.#candidates = parsed.map(c => new Candidate(c.id, c.name, c.voteCount));
        }
        if (savedStatus) {
            this.#isClosed = JSON.parse(savedStatus);
        }
    }

    reset() {
        this.#voters = [];
        this.#candidates = [];
        this.#isClosed = false;
        this.saveData();
    }
}

// --- UI Application Logic ---

class App {
    constructor() {
        this.election = new Election();
        this.chartInstance = null;
        this.init();
    }

    init() {
        this.renderCandidates();
        this.renderVotersList();
        this.updateElectionStatusUI();

        // Hide register button if user has already registered in this session
        if (localStorage.getItem('vs_user_registered') === 'true') {
            const navRegBtn = document.getElementById('nav-register-btn');
            if (navRegBtn) navRegBtn.style.display = 'none';
        }
    }

    showPage(pageId) {
        document.querySelectorAll('.page').forEach(page => {
            page.classList.remove('active');
        });
        document.getElementById(pageId).classList.add('active');

        if (pageId === 'results-page') {
            this.renderResults();
        } else if (pageId === 'vote-page') {
            this.renderCandidates();
        } else if (pageId === 'register-page') {
            this.renderVotersList();
        }
    }

    showNotification(message, isError = false) {
        const container = document.getElementById('notification-container');
        const toast = document.createElement('div');
        toast.className = `toast ${isError ? 'toast-error' : 'toast-success'}`;
        toast.textContent = message;

        container.appendChild(toast);

        // Remove toast after 3 seconds
        setTimeout(() => {
            toast.style.opacity = '0';
            toast.style.transform = 'translateY(-20px)';
            setTimeout(() => toast.remove(), 300);
        }, 3000);
    }

    handleRegisterVoter() {
        const idInput = document.getElementById('reg-voter-id');
        const nameInput = document.getElementById('reg-voter-name');
        
        const id = idInput.value.trim();
        const name = nameInput.value.trim();

        if (!id || !name) {
            this.showNotification("Please fill in all fields.", true);
            return;
        }

        const result = this.election.addVoter(id, name);
        this.showNotification(result.message, !result.success);

        if (result.success) {
            // Pre-fill the Voter ID in the vote section
            const voteVoterId = document.getElementById('vote-voter-id');
            if (voteVoterId) {
                voteVoterId.value = id;
            }

            idInput.value = '';
            nameInput.value = '';
            this.renderVotersList();
            
            // Mark user as registered and hide the register button
            localStorage.setItem('vs_user_registered', 'true');
            const navRegBtn = document.getElementById('nav-register-btn');
            if (navRegBtn) navRegBtn.style.display = 'none';
            
            // Redirect directly to the vote page
            this.showPage('vote-page');
            setTimeout(() => {
                this.showNotification("Redirected to voting area. You may now cast your vote.", false);
            }, 500);
        }
    }

    handleAddCandidate() {
        const idInput = document.getElementById('add-candidate-id');
        const nameInput = document.getElementById('add-candidate-name');
        
        const id = idInput.value.trim();
        const name = nameInput.value.trim();

        if (!id || !name) {
            this.showNotification("Please fill in all fields.", true);
            return;
        }

        const result = this.election.addCandidate(id, name);
        this.showNotification(result.message, !result.success);

        if (result.success) {
            idInput.value = '';
            nameInput.value = '';
            this.renderCandidates();
        }
    }

    handleVote(candidateId) {
        const voterIdInput = document.getElementById('vote-voter-id');
        const voterId = voterIdInput.value.trim();

        if (!voterId) {
            this.showNotification("Please enter your Voter ID first.", true);
            voterIdInput.focus();
            return;
        }

        const result = this.election.castVote(voterId, candidateId);
        this.showNotification(result.message, !result.success);

        if (result.success) {
            voterIdInput.value = '';
            this.showPage('results-page');
        }
    }

    renderCandidates() {
        const grid = document.getElementById('candidates-grid');
        grid.innerHTML = '';
        
        const candidates = this.election.getCandidates();

        if (candidates.length === 0) {
            grid.innerHTML = '<p class="text-muted">No candidates available. Please add candidates first.</p>';
            return;
        }

        candidates.forEach(candidate => {
            const card = document.createElement('div');
            card.className = 'candidate-card';
            card.innerHTML = `
                <div class="candidate-avatar">${candidate.getName().charAt(0).toUpperCase()}</div>
                <h3>${candidate.getName()}</h3>
                <p class="text-muted">ID: ${candidate.getId()}</p>
                <button class="btn-primary w-100 mt-10" onclick="app.handleVote('${candidate.getId()}')" ${this.election.isClosed() ? 'disabled' : ''}>Vote</button>
            `;
            grid.appendChild(card);
        });
    }

    renderVotersList() {
        const list = document.getElementById('voters-list');
        list.innerHTML = '';
        
        const voters = this.election.getVoters();
        
        if (voters.length === 0) {
            list.innerHTML = '<li>No voters registered yet.</li>';
            return;
        }

        voters.forEach(voter => {
            const li = document.createElement('li');
            li.innerHTML = `
                <span><strong>${voter.getName()}</strong> (${voter.getId()})</span>
                <span class="badge ${voter.getVotingStatus() ? 'badge-voted' : 'badge-pending'}">
                    ${voter.getVotingStatus() ? 'Voted' : 'Pending'}
                </span>
            `;
            list.appendChild(li);
        });
    }

    renderResults() {
        const list = document.getElementById('results-list');
        const banner = document.getElementById('winner-banner');
        list.innerHTML = '';
        
        const results = this.election.getResults();
        
        // Update Winner Banner
        const winners = this.election.declareWinner();
        if (winners && winners.length > 0) {
            banner.style.display = 'block';
            if (winners.length === 1) {
                banner.innerHTML = `<h3>Leading Candidate: ${winners[0].getName()}</h3><p>with ${winners[0].getVoteCount()} votes</p>`;
            } else {
                const names = winners.map(w => w.getName()).join(' & ');
                banner.innerHTML = `<h3>It's a Tie!</h3><p>${names} each have ${winners[0].getVoteCount()} votes</p>`;
            }
        } else {
            banner.style.display = 'none';
        }

        // Prepare data for Chart.js
        const labels = [];
        const data = [];
        const backgroundColors = [];

        results.forEach((candidate, index) => {
            labels.push(candidate.getName());
            data.push(candidate.getVoteCount());
            // Alternate colors for chart
            backgroundColors.push(index % 2 === 0 ? '#0f766e' : '#334155');
            
            const item = document.createElement('div');
            item.className = 'result-item';
            item.innerHTML = `
                <div class="result-info">
                    <strong>${candidate.getName()}</strong>
                    <span>${candidate.getVoteCount()} votes</span>
                </div>
            `;
            list.appendChild(item);
        });

        // Update Chart
        this.updateChart(labels, data, backgroundColors);
    }

    updateChart(labels, data, backgroundColors) {
        const ctx = document.getElementById('resultsChart').getContext('2d');
        
        if (this.chartInstance) {
            this.chartInstance.data.labels = labels;
            this.chartInstance.data.datasets[0].data = data;
            this.chartInstance.data.datasets[0].backgroundColor = backgroundColors;
            this.chartInstance.update();
        } else {
            this.chartInstance = new Chart(ctx, {
                type: 'bar',
                data: {
                    labels: labels,
                    datasets: [{
                        label: 'Votes',
                        data: data,
                        backgroundColor: backgroundColors,
                        borderRadius: 6,
                    }]
                },
                options: {
                    responsive: true,
                    maintainAspectRatio: false,
                    plugins: {
                        legend: { display: false }
                    },
                    scales: {
                        y: {
                            beginAtZero: true,
                            ticks: { stepSize: 1 }
                        }
                    }
                }
            });
        }
    }

    toggleElection() {
        const isClosed = this.election.toggleStatus();
        this.updateElectionStatusUI();
        this.showNotification(isClosed ? "Election is now CLOSED." : "Election is now OPEN.");
        if (document.getElementById('vote-page').classList.contains('active')) {
            this.renderCandidates();
        }
    }

    updateElectionStatusUI() {
        const isClosed = this.election.isClosed();
        const toggleBtn = document.getElementById('toggle-election-btn');
        const msgDiv = document.getElementById('election-closed-msg');
        const voteContent = document.getElementById('vote-section-content');

        if (toggleBtn) {
            toggleBtn.textContent = isClosed ? "Open Election" : "Close Election";
            toggleBtn.className = isClosed ? "btn-primary" : "btn-secondary";
        }

        if (isClosed) {
            if(msgDiv) msgDiv.style.display = 'block';
            if(voteContent) voteContent.style.opacity = '0.5';
        } else {
            if(msgDiv) msgDiv.style.display = 'none';
            if(voteContent) voteContent.style.opacity = '1';
        }
    }

    resetElection() {
        if (confirm("Are you sure you want to completely reset all election data? This cannot be undone.")) {
            this.election.reset();
            this.showNotification("Election data reset successfully.");
            this.init();
            if (this.chartInstance) {
                this.chartInstance.destroy();
                this.chartInstance = null;
            }
            this.renderResults();
        }
    }
}

// Initialize Application
const app = new App();
