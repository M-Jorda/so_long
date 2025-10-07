include Makefile.vars

all:	$(LIB) $(NAME)

$(LIB):
	@cmake $(LIBMLX) -B $(LIBMLX)/build && make -C $(LIBMLX)/build -j4
	@make -s -C $(LIBFT_DIR);

$(NAME):	$(OBJS)
	@make -s -C $(LIBFT_DIR);
	@$(CC) $(CFLAGS) $(OBJS) -o $@ $(LIBS)
	@$(PRINT) $(BANNER)

mandatory_directory:
	@mkdir -p $(MAN_DIR)$(MAP)
	@mkdir -p $(MAN_DIR)$(UTL)
	@mkdir -p $(MAN_DIR)$(GRA)

$(OBJS_DIR)%.o:	%.c | mandatory_directory bonus_directory bonus_pp_directory
				@$(CC) $(CFLAGS) -c $< -o $@

# ********************************** BONUS *********************************** #

bonus: $(LIB) $(BNS_NM)

$(BNS_NM): $(BNS_OBJS)
	@make -s -C $(LIBFT_DIR);
	@$(CC) $(CFLAGS) $(BNS_OBJS) -o $@ $(LIBS)
	@$(PRINT) $(BNS_BANNER)

bonus_directory:
	@mkdir -p $(BNS_DIR)$(MAPB)
	@mkdir -p $(BNS_DIR)$(UTLB)
	@mkdir -p $(BNS_DIR)$(GRAB)

# ******************************** BONUS_PP ********************************** #

bonus_pp: $(LIB) $(BNS_NME)

$(BNS_NME): $(BNS_OBJS_PP)
	@make -s -C $(LIBFT_DIR);
	@$(CC) $(CFLAGS) $(BNS_OBJS_PP) -o $@ $(LIBS)
	@$(PRINT) $(BNS_BANNER)

bonus_pp_directory: 
	@mkdir -p $(BNS_DIR_PP)$(BNS_P)
	@mkdir -p $(BNS_DIR_PP)$(MAPBP)
	@mkdir -p $(BNS_DIR_PP)$(UTLBP)
	@mkdir -p $(BNS_DIR_PP)$(GRABP)
	@mkdir -p $(BNS_DIR_PP)$(STATP)
	@mkdir -p $(BNS_DIR_PP)$(SPTLP)

# $(BNS_DIR_PP)%.o:	%.c | mandatory_directory bonus_directory bonus_pp_directory
# 				@$(CC) $(CFLAGS) -c $< -o $@

# ********************************** DEBUG *********************************** #

debug: 	$(LIB) $(OBJS)
	@$(CC) -g -o $(NAME) $(SRCS) libft/libft.a 
	@$(PRINT) $(DEBUG_BANNER)

# ********************************** A.OUT *********************************** #

$(APP):	
	@make $(APP) -s -C $(LIBFT_DIR)
	@find -name $(APP) -delete


# ********************************** CLEAN *********************************** #

clean:	
	@make clean -s -C $(LIBFT_DIR)
	@$(RM)r $(OBJS_DIR)

# ********************************** FCLEAN ********************************** #

fclean:	clean 
	@make fclean -s -C $(LIBFT_DIR)
	@$(RM) $(NAME) $(BNS_NM) $(BNS_NME)

fclean_man: clean
	@make fclean -s -C $(LIBFT_DIR)
	@$(RM) $(NAME)

fclean_bns:	clean 
	@make fclean -s -C $(LIBFT_DIR)
	@$(RM) $(BNS_NM)

fclean_bns_pp:	clean 
	@make fclean -s -C $(LIBFT_DIR)
	@$(RM) $(BNS_NME)

# ************************************ RE ************************************ #

re:			fclean_man all

rebonus:	fclean_bns bonus

rebonus_pp:	fclean_bns_pp bonus_pp

party:
	@printf "\033c"
	@echo "\n\$(P)♪┏(・o･)┛♪"
	@sleep 1
	@printf "\033c"
	@echo "$(Y)♪┗(・o･)┓♪"
	@sleep 1
	@printf "\033c"
	@echo "\n$(B)♪┏(・o･)┛♪"
	@sleep 1
	@printf "\033c"
	@echo "$(V)♪┗(・o･)┓♪\n"

parrot: 
		@curl parrot.live

# ********************************** PHONY *********************************** #

.PHONY:	all bonus debug a.out clean fclean re rebonus party parrot
