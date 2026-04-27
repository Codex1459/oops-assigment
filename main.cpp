#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0600
#define _WIN32_IE 0x0600
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <ctime>
#include <sstream>

// Enable visual styles
#pragma comment(linker,"\"/manifestdependency:type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#pragma comment(lib, "comctl32.lib")

// --- Data Models (Keep but adapt for GUI) ---

class Candidate {
private:
    std::string candidateId;
    std::string name;
    int voteCount;

public:
    Candidate() : candidateId(""), name(""), voteCount(0) {}
    Candidate(const std::string& id, const std::string& n) : candidateId(id), name(n), voteCount(0) {}

    std::string getCandidateId() const { return candidateId; }
    std::string getName() const { return name; }
    int getVoteCount() const { return voteCount; }
    void addVote() { voteCount++; }
};

class Voter {
private:
    std::string voterId;
    std::string name;
    bool hasVoted;

public:
    Voter() : voterId(""), name(""), hasVoted(false) {}
    Voter(const std::string& id, const std::string& n) : voterId(id), name(n), hasVoted(false) {}

    std::string getVoterId() const { return voterId; }
    std::string getName() const { return name; }
    bool getHasVoted() const { return hasVoted; }
    void markAsVoted() { hasVoted = true; }
};

class Vote {
private:
    std::string voteId;
    std::string voterId;
    std::string candidateId;
    std::time_t timestamp;

public:
    Vote(const std::string& vid, const std::string& vtrId, const std::string& candId) 
        : voteId(vid), voterId(vtrId), candidateId(candId) {
        timestamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    }

    std::string getVoteId() const { return voteId; }
};

class Election {
private:
    std::string electionName;
    std::unordered_map<std::string, Voter> voters;
    std::unordered_map<std::string, Candidate> candidates;
    std::vector<Vote> votes;
    int voteCounter;

public:
    Election(std::string name) : electionName(name), voteCounter(1) {}

    bool registerVoter(const std::string& voterId, const std::string& name, std::string& msg) {
        if (voterId.empty() || name.empty()) {
            msg = "Error: Voter ID and Name cannot be empty.";
            return false;
        }
        if (voters.find(voterId) != voters.end()) {
            msg = "Error: Voter ID " + voterId + " is already registered.";
            return false;
        }
        voters[voterId] = Voter(voterId, name);
        msg = "Voter " + name + " successfully registered.";
        return true;
    }

    bool registerCandidate(const std::string& candidateId, const std::string& name, std::string& msg) {
        if (candidateId.empty() || name.empty()) {
            msg = "Error: Candidate ID and Name cannot be empty.";
            return false;
        }
        if (candidates.find(candidateId) != candidates.end()) {
            msg = "Error: Candidate ID " + candidateId + " is already registered.";
            return false;
        }
        candidates[candidateId] = Candidate(candidateId, name);
        msg = "Candidate " + name + " successfully registered.";
        return true;
    }

    bool castVote(const std::string& voterId, const std::string& candidateId, std::string& msg) {
        if (voters.find(voterId) == voters.end()) {
            msg = "Error: Voter ID " + voterId + " not found.";
            return false;
        }
        if (candidates.find(candidateId) == candidates.end()) {
            msg = "Error: Candidate ID " + candidateId + " not found.";
            return false;
        }
        if (voters[voterId].getHasVoted()) {
            msg = "Error: Voter ID " + voterId + " has already cast a vote.";
            return false;
        }

        voters[voterId].markAsVoted();
        candidates[candidateId].addVote();

        std::ostringstream oss;
        oss << "V" << std::setw(4) << std::setfill('0') << voteCounter++;
        std::string newVoteId = oss.str();
        
        votes.emplace_back(newVoteId, voterId, candidateId);

        msg = "Vote successfully cast for " + candidates[candidateId].getName() + ".\nYour Vote ID is: " + newVoteId;
        return true;
    }

    std::vector<Candidate> getSortedCandidates() {
        std::vector<Candidate> sorted;
        for (auto const& pair : candidates) sorted.push_back(pair.second);
        std::sort(sorted.begin(), sorted.end(), [](const Candidate& a, const Candidate& b) {
            return a.getVoteCount() > b.getVoteCount();
        });
        return sorted;
    }

    std::string getWinner() {
        if (candidates.empty()) return "No candidates registered.";
        int maxVotes = -1;
        std::vector<Candidate> winners;
        for (auto const& pair : candidates) {
            if (pair.second.getVoteCount() > maxVotes) {
                maxVotes = pair.second.getVoteCount();
                winners.clear();
                winners.push_back(pair.second);
            } else if (pair.second.getVoteCount() == maxVotes) {
                winners.push_back(pair.second);
            }
        }
        if (maxVotes <= 0) return "No votes cast.";
        if (winners.size() == 1) return "Winner: " + winners[0].getName() + " (" + std::to_string(maxVotes) + " votes)";
        std::string res = "Tie: ";
        for (const auto& w : winners) res += w.getName() + ", ";
        return res;
    }

    std::string getName() const { return electionName; }
};

// --- GUI Implementation ---

Election g_Election("National Election 2026");

// Control IDs
enum {
    ID_LBL_VOTER_ID = 101, ID_EDIT_VOTER_ID,
    ID_LBL_VOTER_NAME, ID_EDIT_VOTER_NAME,
    ID_BTN_REG_VOTER,
    ID_LBL_CAND_ID, ID_EDIT_CAND_ID,
    ID_LBL_CAND_NAME, ID_EDIT_CAND_NAME,
    ID_BTN_REG_CAND,
    ID_LBL_VOTE_VOTER_ID, ID_EDIT_VOTE_VOTER_ID,
    ID_LBL_VOTE_CAND_LIST, ID_LIST_CANDIDATES,
    ID_BTN_CAST_VOTE,
    ID_BTN_REFRESH_RESULTS,
    ID_LIST_RESULTS,
    ID_LBL_WINNER
};

// Colors & Styles
const COLORREF CLR_BG = RGB(15, 23, 42);
const COLORREF CLR_SURFACE = RGB(30, 41, 59);
const COLORREF CLR_ACCENT = RGB(56, 189, 248);
const COLORREF CLR_TEXT = RGB(241, 245, 249);
const COLORREF CLR_TEXT_MUTED = RGB(148, 163, 184);

HBRUSH hBrBg, hBrSurface;
HFONT hFont, hFontBold;
HWND hEditVoterId, hEditVoterName, hEditCandId, hEditCandName;
HWND hEditVoteVoterId, hListCandidates, hListResults, hLblWinner;

void RefreshCandidateList() {
    SendMessage(hListCandidates, LB_RESETCONTENT, 0, 0);
    auto cands = g_Election.getSortedCandidates();
    for (const auto& c : cands) {
        std::string item = c.getName() + " (ID: " + c.getCandidateId() + ")";
        SendMessage(hListCandidates, LB_ADDSTRING, 0, (LPARAM)item.c_str());
    }
}

void RefreshResults() {
    SendMessage(hListResults, LB_RESETCONTENT, 0, 0);
    auto cands = g_Election.getSortedCandidates();
    for (const auto& c : cands) {
        std::string item = c.getName() + ": " + std::to_string(c.getVoteCount()) + " votes";
        SendMessage(hListResults, LB_ADDSTRING, 0, (LPARAM)item.c_str());
    }
    SetWindowText(hLblWinner, g_Election.getWinner().c_str());
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        hBrBg = CreateSolidBrush(CLR_BG);
        hBrSurface = CreateSolidBrush(CLR_SURFACE);
        hFont = CreateFont(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        hFontBold = CreateFont(-16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // Registration Section
        HWND lblRegVoter = CreateWindow("Static", "REGISTRATION CENTER", WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 20, 260, 25, hwnd, NULL, NULL, NULL);
        SendMessage(lblRegVoter, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        CreateWindow("Static", "Voter ID:", WS_VISIBLE | WS_CHILD, 20, 55, 80, 20, hwnd, (HMENU)ID_LBL_VOTER_ID, NULL, NULL);
        hEditVoterId = CreateWindowEx(WS_EX_CLIENTEDGE, "Edit", "", WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 110, 52, 170, 24, hwnd, (HMENU)ID_EDIT_VOTER_ID, NULL, NULL);
        CreateWindow("Static", "Name:", WS_VISIBLE | WS_CHILD, 20, 85, 80, 20, hwnd, (HMENU)ID_LBL_VOTER_NAME, NULL, NULL);
        hEditVoterName = CreateWindowEx(WS_EX_CLIENTEDGE, "Edit", "", WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 110, 82, 170, 24, hwnd, (HMENU)ID_EDIT_VOTER_NAME, NULL, NULL);
        CreateWindow("Button", "Register Voter", WS_VISIBLE | WS_CHILD, 110, 115, 170, 30, hwnd, (HMENU)ID_BTN_REG_VOTER, NULL, NULL);

        HWND lblRegCand = CreateWindow("Static", "CANDIDATE ENTRY", WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 170, 260, 25, hwnd, NULL, NULL, NULL);
        SendMessage(lblRegCand, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        CreateWindow("Static", "Cand. ID:", WS_VISIBLE | WS_CHILD, 20, 200, 80, 20, hwnd, (HMENU)ID_LBL_CAND_ID, NULL, NULL);
        hEditCandId = CreateWindowEx(WS_EX_CLIENTEDGE, "Edit", "", WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 110, 197, 170, 24, hwnd, (HMENU)ID_EDIT_CAND_ID, NULL, NULL);
        CreateWindow("Static", "Name:", WS_VISIBLE | WS_CHILD, 20, 230, 80, 20, hwnd, (HMENU)ID_LBL_CAND_NAME, NULL, NULL);
        hEditCandName = CreateWindowEx(WS_EX_CLIENTEDGE, "Edit", "", WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 110, 227, 170, 24, hwnd, (HMENU)ID_EDIT_CAND_NAME, NULL, NULL);
        CreateWindow("Button", "Register Candidate", WS_VISIBLE | WS_CHILD, 110, 260, 170, 30, hwnd, (HMENU)ID_BTN_REG_CAND, NULL, NULL);

        // Voting Section
        HWND lblVote = CreateWindow("Static", "VOTING BOOTH", WS_VISIBLE | WS_CHILD | SS_CENTER, 320, 20, 260, 25, hwnd, NULL, NULL, NULL);
        SendMessage(lblVote, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        CreateWindow("Static", "Your ID:", WS_VISIBLE | WS_CHILD, 320, 55, 80, 20, hwnd, (HMENU)ID_LBL_VOTE_VOTER_ID, NULL, NULL);
        hEditVoteVoterId = CreateWindowEx(WS_EX_CLIENTEDGE, "Edit", "", WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL, 410, 52, 170, 24, hwnd, (HMENU)ID_EDIT_VOTE_VOTER_ID, NULL, NULL);
        CreateWindow("Static", "Select Candidate:", WS_VISIBLE | WS_CHILD, 320, 85, 260, 20, hwnd, (HMENU)ID_LBL_VOTE_CAND_LIST, NULL, NULL);
        hListCandidates = CreateWindowEx(WS_EX_CLIENTEDGE, "ListBox", "", WS_VISIBLE | WS_CHILD | LBS_NOTIFY | WS_VSCROLL | WS_BORDER, 320, 110, 260, 100, hwnd, (HMENU)ID_LIST_CANDIDATES, NULL, NULL);
        CreateWindow("Button", "CAST VOTE", WS_VISIBLE | WS_CHILD, 320, 220, 260, 45, hwnd, (HMENU)ID_BTN_CAST_VOTE, NULL, NULL);

        // Results Section
        HWND lblResults = CreateWindow("Static", "LIVE ELECTION RESULTS", WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 320, 560, 25, hwnd, NULL, NULL, NULL);
        SendMessage(lblResults, WM_SETFONT, (WPARAM)hFontBold, TRUE);
        hListResults = CreateWindowEx(WS_EX_CLIENTEDGE, "ListBox", "", WS_VISIBLE | WS_CHILD | WS_VSCROLL | WS_BORDER, 20, 355, 560, 100, hwnd, (HMENU)ID_LIST_RESULTS, NULL, NULL);
        hLblWinner = CreateWindow("Static", "Awaiting Votes...", WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 465, 560, 25, hwnd, (HMENU)ID_LBL_WINNER, NULL, NULL);
        SendMessage(hLblWinner, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        // Apply base font to remaining children
        HWND hChild = GetWindow(hwnd, GW_CHILD);
        while (hChild) {
            if (SendMessage(hChild, WM_GETFONT, 0, 0) == 0)
                SendMessage(hChild, WM_SETFONT, (WPARAM)hFont, TRUE);
            hChild = GetWindow(hChild, GW_HWNDNEXT);
        }

        RefreshCandidateList();
        RefreshResults();
        return 0;
    }
    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, CLR_TEXT);
        SetBkColor(hdc, CLR_BG);
        return (LRESULT)hBrBg;
    }
    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, CLR_TEXT);
        SetBkColor(hdc, CLR_SURFACE);
        return (LRESULT)hBrSurface;
    }
    case WM_CTLCOLORLISTBOX: {
        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, CLR_ACCENT);
        SetBkColor(hdc, CLR_SURFACE);
        return (LRESULT)hBrSurface;
    }
    case WM_ERASEBKGND: {
        RECT rect;
        GetClientRect(hwnd, &rect);
        FillRect((HDC)wParam, &rect, hBrBg);
        return 1;
    }
    case WM_COMMAND: {
        int wmId = LOWORD(wParam);
        if (wmId == ID_BTN_REG_VOTER) {
            char id[100], name[100];
            GetWindowText(hEditVoterId, id, 100);
            GetWindowText(hEditVoterName, name, 100);
            std::string msg;
            if (g_Election.registerVoter(id, name, msg)) {
                MessageBox(hwnd, msg.c_str(), "Success", MB_OK | MB_ICONINFORMATION);
                SetWindowText(hEditVoterId, "");
                SetWindowText(hEditVoterName, "");
            } else {
                MessageBox(hwnd, msg.c_str(), "Error", MB_OK | MB_ICONERROR);
            }
        }
        else if (wmId == ID_BTN_REG_CAND) {
            char id[100], name[100];
            GetWindowText(hEditCandId, id, 100);
            GetWindowText(hEditCandName, name, 100);
            std::string msg;
            if (g_Election.registerCandidate(id, name, msg)) {
                MessageBox(hwnd, msg.c_str(), "Success", MB_OK | MB_ICONINFORMATION);
                SetWindowText(hEditCandId, "");
                SetWindowText(hEditCandName, "");
                RefreshCandidateList();
            } else {
                MessageBox(hwnd, msg.c_str(), "Error", MB_OK | MB_ICONERROR);
            }
        }
        else if (wmId == ID_BTN_CAST_VOTE) {
            char vId[100];
            GetWindowText(hEditVoteVoterId, vId, 100);
            int sel = SendMessage(hListCandidates, LB_GETCURSEL, 0, 0);
            if (sel == LB_ERR) {
                MessageBox(hwnd, "Please select a candidate from the list.", "Error", MB_OK | MB_ICONWARNING);
                return 0;
            }
            char candText[200];
            SendMessage(hListCandidates, LB_GETTEXT, sel, (LPARAM)candText);
            
            // Extract ID from "(ID: XXX)"
            std::string s(candText);
            size_t idPos = s.find("ID: ");
            if (idPos != std::string::npos) {
                size_t start = idPos + 4;
                size_t end = s.find(")", start);
                if (end != std::string::npos) {
                    std::string cId = s.substr(start, end - start);
                    std::string msg;
                    if (g_Election.castVote(vId, cId, msg)) {
                        MessageBox(hwnd, msg.c_str(), "Vote Cast", MB_OK | MB_ICONINFORMATION);
                        SetWindowText(hEditVoteVoterId, "");
                        RefreshResults();
                    } else {
                        MessageBox(hwnd, msg.c_str(), "Error", MB_OK | MB_ICONERROR);
                    }
                } else {
                    MessageBox(hwnd, "Invalid candidate selection format.", "Error", MB_OK | MB_ICONERROR);
                }
            } else {
                MessageBox(hwnd, "Could not find Candidate ID in selection.", "Error", MB_OK | MB_ICONERROR);
            }
        }
        return 0;
    }
    case WM_DESTROY:
        DeleteObject(hFont);
        DeleteObject(hFontBold);
        DeleteObject(hBrBg);
        DeleteObject(hBrSurface);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&icex);

    const char CLASS_NAME[] = "VotingSystemWindowClass";
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Secure Online Voting System v1.0",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 620, 520,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}