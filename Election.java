import java.util.*;

public class Election {
    private String electionName;
    private Map<String, Voter> voters;
    private Map<String, Candidate> candidates;
    private List<Vote> votes;
    private int voteCounter;

    public Election(String electionName) {
        this.electionName = electionName;
        this.voters = new HashMap<>();
        this.candidates = new HashMap<>();
        this.votes = new ArrayList<>();
        this.voteCounter = 1;
    }

    public void registerVoter(String voterId, String name) {
        if (voters.containsKey(voterId)) {
            System.out.println("Error: Voter ID " + voterId + " is already registered.");
            return;
        }
        voters.put(voterId, new Voter(voterId, name));
        System.out.println("Voter " + name + " successfully registered.");
    }

    public void registerCandidate(String candidateId, String name) {
        if (candidates.containsKey(candidateId)) {
            System.out.println("Error: Candidate ID " + candidateId + " is already registered.");
            return;
        }
        candidates.put(candidateId, new Candidate(candidateId, name));
        System.out.println("Candidate " + name + " successfully registered.");
    }

    public void castVote(String voterId, String candidateId) {
        Voter voter = voters.get(voterId);
        Candidate candidate = candidates.get(candidateId);

        if (voter == null) {
            System.out.println("Error: Voter ID " + voterId + " not found.");
            return;
        }
        if (candidate == null) {
            System.out.println("Error: Candidate ID " + candidateId + " not found.");
            return;
        }
        if (voter.hasVoted()) {
            System.out.println("Error: Voter ID " + voterId + " has already cast a vote.");
            return;
        }

        // Cast the vote
        voter.markAsVoted();
        candidate.addVote();
        
        String voteId = "V" + String.format("%04d", voteCounter++);
        Vote vote = new Vote(voteId, voterId, candidateId);
        votes.add(vote);

        System.out.println("Vote successfully cast for " + candidate.getName() + " by " + voter.getName() + ".");
    }

    public void displayResults() {
        System.out.println("\n--- Election Results: " + electionName + " ---");
        System.out.println("Total Votes Cast: " + votes.size());
        
        for (Candidate candidate : candidates.values()) {
            System.out.println("Candidate: " + candidate.getName() + " (ID: " + candidate.getCandidateId() + ") - Votes: " + candidate.getVoteCount());
        }
        
        System.out.println("-------------------------------------");
    }

    public void displayWinner() {
        if (candidates.isEmpty()) {
            System.out.println("No candidates registered in this election.");
            return;
        }

        int maxVotes = -1;
        List<Candidate> winners = new ArrayList<>();

        for (Candidate candidate : candidates.values()) {
            if (candidate.getVoteCount() > maxVotes) {
                maxVotes = candidate.getVoteCount();
                winners.clear();
                winners.add(candidate);
            } else if (candidate.getVoteCount() == maxVotes) {
                winners.add(candidate);
            }
        }

        if (maxVotes == 0) {
            System.out.println("No votes were cast in this election.");
            return;
        }

        if (winners.size() == 1) {
            System.out.println("Winner: " + winners.get(0).getName() + " with " + maxVotes + " votes!");
        } else {
            System.out.println("It's a tie between:");
            for (Candidate w : winners) {
                System.out.println("- " + w.getName() + " (" + maxVotes + " votes)");
            }
        }
    }
}
