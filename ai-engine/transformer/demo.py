from runtime import forward,greedy
if __name__=="__main__":
 w={"embedding":[[0.1,0.2],[0.2,0.1]],"attention":{"q":[[1,0],[0,1]],"k":[[1,0],[0,1]],"v":[[1,0],[0,1]]},"ff1":[[1,0],[0,1]],"ff2":[[1,0],[0,1]],"lm_head":[[1,0],[0,1]]}
 logits=forward(0,w); print("logits:",logits,"greedy next id:",greedy(logits))
