import java.time.LocalDateTime;

public class Vote {
    private String voteId;
    private String voterId;
    private String candidateId;
    private LocalDateTime timestamp;

    public Vote(String voteId, String voterId, String candidateId) {
        this.voteId = voteId;
        this.voterId = voterId;
        this.candidateId = candidateId;
        this.timestamp = LocalDateTime.now();
    }

    public String getVoteId() {
        return voteId;
    }

    public String getVoterId() {
        return voterId;
    }

    public String getCandidateId() {
        return candidateId;
    }

    public LocalDateTime getTimestamp() {
        return timestamp;
    }
}
